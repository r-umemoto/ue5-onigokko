#include "OnigokkoGameMode.h"
#include "OnigokkoCharacter.h"
#include "OnigokkoHUD.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

AOnigokkoGameMode::AOnigokkoGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = AOnigokkoCharacter::StaticClass();
    HUDClass = AOnigokkoHUD::StaticClass();
}

void AOnigokkoGameMode::BeginPlay()
{
    Super::BeginPlay();

    BuildArena();

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    SpawnedOni = World->SpawnActor<AOnigokkoCharacter>(
        AOnigokkoCharacter::StaticClass(),
        FVector(1000.0f, 1000.0f, 120.0f),
        FRotator::ZeroRotator,
        SpawnParams);

    if (SpawnedOni)
    {
        SpawnedOni->bIsOni = true;
        SpawnedOni->ApplyRoleVisuals();
    }

    RestartRound();
}

void AOnigokkoGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // Allow instant restart with R key at any time
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (PC->WasInputKeyJustPressed(EKeys::R))
        {
            RestartRound();
            return;
        }
    }

    if (RoundState == EOnigokkoRoundState::Countdown)
    {
        CountdownRemaining -= DeltaSeconds;
        if (CountdownRemaining <= 0.0f)
        {
            CountdownRemaining = 0.0f;
            RoundState = EOnigokkoRoundState::Playing;
            UE_LOG(LogTemp, Display, TEXT("[Onigokko] Round started!"));
        }
    }
    else if (RoundState == EOnigokkoRoundState::Playing)
    {
        SurvivalTimeRemaining -= DeltaSeconds;
        if (SurvivalTimeRemaining <= 0.0f)
        {
            SurvivalTimeRemaining = 0.0f;
            RoundState = EOnigokkoRoundState::Escaped;
            UE_LOG(LogTemp, Display, TEXT("[Onigokko] ESCAPED! Runner survived the full round!"));
        }
    }
}

void AOnigokkoGameMode::NotifyRunnerCaught()
{
    if (RoundState == EOnigokkoRoundState::Playing)
    {
        RoundState = EOnigokkoRoundState::Caught;
        UE_LOG(LogTemp, Display, TEXT("[Onigokko] CAUGHT! Oni tagged the Runner!"));
    }
}

void AOnigokkoGameMode::RestartRound()
{
    RoundState = EOnigokkoRoundState::Countdown;
    CountdownRemaining = CountdownSeconds;
    SurvivalTimeRemaining = RoundDurationSeconds;

    if (AOnigokkoCharacter* PlayerChar = Cast<AOnigokkoCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0)))
    {
        PlayerChar->SetActorLocation(FVector(-600.0f, -600.0f, 120.0f), false, nullptr, ETeleportType::TeleportPhysics);
        PlayerChar->ResetRoundState();
    }

    if (SpawnedOni)
    {
        SpawnedOni->SetActorLocation(FVector(950.0f, 950.0f, 120.0f), false, nullptr, ETeleportType::TeleportPhysics);
        SpawnedOni->ResetRoundState();
    }
}

void AOnigokkoGameMode::BuildArena()
{
    // 30m x 30m floor (Engine Cube is 100cm = 1m)
    SpawnBoxGeometry(FVector(0.0f, 0.0f, -50.0f), FVector(30.0f, 30.0f, 1.0f));

    // 4 perimeter boundary walls (height 3m, thickness 1m)
    SpawnBoxGeometry(FVector(1550.0f, 0.0f, 150.0f), FVector(1.0f, 32.0f, 3.0f));
    SpawnBoxGeometry(FVector(-1550.0f, 0.0f, 150.0f), FVector(1.0f, 32.0f, 3.0f));
    SpawnBoxGeometry(FVector(0.0f, 1550.0f, 150.0f), FVector(30.0f, 1.0f, 3.0f));
    SpawnBoxGeometry(FVector(0.0f, -1550.0f, 150.0f), FVector(30.0f, 1.0f, 3.0f));

    // Generated park obstacles (loaded from ue5-ai-pipeline output)
    const TCHAR* CratePath = TEXT("/Game/Generated/Props/prop_obstacle_crate/StaticMeshes/prop_obstacle_crate.prop_obstacle_crate");
    const TCHAR* PillarPath = TEXT("/Game/Generated/Props/prop_pillar/StaticMeshes/prop_pillar.prop_pillar");

    SpawnObstacle(CratePath, FVector(450.0f, 300.0f, 0.0f));
    SpawnObstacle(CratePath, FVector(-450.0f, -300.0f, 0.0f));
    SpawnObstacle(CratePath, FVector(450.0f, -450.0f, 0.0f));
    SpawnObstacle(CratePath, FVector(-450.0f, 450.0f, 0.0f));

    SpawnObstacle(PillarPath, FVector(0.0f, 650.0f, 0.0f));
    SpawnObstacle(PillarPath, FVector(0.0f, -650.0f, 0.0f));
    SpawnObstacle(PillarPath, FVector(700.0f, 0.0f, 0.0f));
    SpawnObstacle(PillarPath, FVector(-700.0f, 0.0f, 0.0f));
}

void AOnigokkoGameMode::SpawnBoxGeometry(const FVector& Location, const FVector& Scale)
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!CubeMesh)
    {
        return;
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator, Params))
    {
        Actor->SetMobility(EComponentMobility::Movable);
        Actor->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
        Actor->SetActorScale3D(Scale);
        Actor->SetMobility(EComponentMobility::Static);
    }
}

void AOnigokkoGameMode::SpawnObstacle(const TCHAR* MeshPath, const FVector& Location)
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshPath);
    if (!Mesh)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Onigokko] Obstacle mesh not found: %s"), MeshPath);
        return;
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator, Params))
    {
        Actor->SetMobility(EComponentMobility::Movable);
        Actor->GetStaticMeshComponent()->SetStaticMesh(Mesh);
        Actor->GetStaticMeshComponent()->SetCollisionProfileName(TEXT("BlockAll"));
        Actor->SetMobility(EComponentMobility::Static);
    }
}
