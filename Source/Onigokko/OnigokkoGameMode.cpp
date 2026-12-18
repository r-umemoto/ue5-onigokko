#include "OnigokkoGameMode.h"
#include "OnigokkoCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"

AOnigokkoGameMode::AOnigokkoGameMode()
{
    DefaultPawnClass = AOnigokkoCharacter::StaticClass();
}

void AOnigokkoGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    // Spawn the AI Oni chaser away from the origin
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    if (AOnigokkoCharacter* Oni = World->SpawnActor<AOnigokkoCharacter>(
            AOnigokkoCharacter::StaticClass(),
            FVector(800.0f, 800.0f, 120.0f),
            FRotator::ZeroRotator,
            SpawnParams))
    {
        Oni->bIsOni = true;
        Oni->ApplyRoleVisuals();
    }

    // Spawn generated obstacles across the arena
    SpawnObstacle(TEXT("/Game/Generated/Props/prop_obstacle_crate/StaticMeshes/prop_obstacle_crate.prop_obstacle_crate"), FVector(350.0f, 200.0f, 0.0f));
    SpawnObstacle(TEXT("/Game/Generated/Props/prop_obstacle_crate/StaticMeshes/prop_obstacle_crate.prop_obstacle_crate"), FVector(-350.0f, -200.0f, 0.0f));
    SpawnObstacle(TEXT("/Game/Generated/Props/prop_pillar/StaticMeshes/prop_pillar.prop_pillar"), FVector(0.0f, 500.0f, 0.0f));
    SpawnObstacle(TEXT("/Game/Generated/Props/prop_pillar/StaticMeshes/prop_pillar.prop_pillar"), FVector(0.0f, -500.0f, 0.0f));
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
        Actor->SetMobility(EComponentMobility::Static);
    }
}
