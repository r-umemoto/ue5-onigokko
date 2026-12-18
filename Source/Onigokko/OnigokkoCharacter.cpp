#include "OnigokkoCharacter.h"
#include "OnigokkoGameMode.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

AOnigokkoCharacter::AOnigokkoCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    GetCapsuleComponent()->InitCapsuleSize(38.0f, 90.0f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 720.0f, 0.0f);

    VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
    VisualMesh->SetupAttachment(GetCapsuleComponent());
    VisualMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
    VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 1450.0f;
    CameraBoom->SetRelativeRotation(FRotator(-58.0f, 0.0f, 0.0f));
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bInheritPitch = false;
    CameraBoom->bInheritYaw = false;
    CameraBoom->bInheritRoll = false;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AOnigokkoCharacter::BeginPlay()
{
    Super::BeginPlay();
    ApplyRoleVisuals();
    ResetRoundState();
}

void AOnigokkoCharacter::ResetRoundState()
{
    CurrentStamina = MaxStamina;
    bIsDashing = false;
    bStaminaExhausted = false;
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->MaxWalkSpeed = bIsOni ? OniBaseSpeed : RunnerWalkSpeed;
}

void AOnigokkoCharacter::ApplyRoleVisuals()
{
    GetCharacterMovement()->MaxWalkSpeed = bIsOni ? OniBaseSpeed : RunnerWalkSpeed;

    const TCHAR* MeshPath = bIsOni
        ? TEXT("/Game/Generated/Characters/char_oni/StaticMeshes/char_oni.char_oni")
        : TEXT("/Game/Generated/Characters/char_runner/StaticMeshes/char_runner.char_runner");

    if (UStaticMesh* LoadedMesh = LoadObject<UStaticMesh>(nullptr, MeshPath))
    {
        VisualMesh->SetStaticMesh(LoadedMesh);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[Onigokko] Generated mesh not found yet: %s"), MeshPath);
    }
}

FVector AOnigokkoCharacter::ComputeOniSteeringDirection(const FVector& TargetLocation) const
{
    FVector Desired = TargetLocation - GetActorLocation();
    Desired.Z = 0.0f;
    if (Desired.IsNearlyZero())
    {
        return FVector::ZeroVector;
    }
    Desired.Normalize();

    // Simple obstacle-avoidance feelers so the Oni steers smoothly around crates & pillars
    UWorld* World = GetWorld();
    if (!World)
    {
        return Desired;
    }

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);
    if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(World, 0))
    {
        QueryParams.AddIgnoredActor(PlayerPawn);
    }

    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);
    const float ProbeDist = 170.0f;
    FHitResult CenterHit;
    if (!World->LineTraceSingleByChannel(CenterHit, Start, Start + Desired * ProbeDist, ECC_Visibility, QueryParams))
    {
        return Desired;
    }

    // Center blocked: probe left (+45 deg) and right (-45 deg) and steer toward the clearer side
    const FVector LeftDir = Desired.RotateAngleAxis(-50.0f, FVector::UpVector);
    const FVector RightDir = Desired.RotateAngleAxis(50.0f, FVector::UpVector);

    FHitResult LeftHit, RightHit;
    const bool bLeftBlocked = World->LineTraceSingleByChannel(LeftHit, Start, Start + LeftDir * ProbeDist, ECC_Visibility, QueryParams);
    const bool bRightBlocked = World->LineTraceSingleByChannel(RightHit, Start, Start + RightDir * ProbeDist, ECC_Visibility, QueryParams);

    if (!bLeftBlocked && bRightBlocked)  { return LeftDir; }
    if (!bRightBlocked && bLeftBlocked)  { return RightDir; }
    if (bLeftBlocked && bRightBlocked)
    {
        return (LeftHit.Distance >= RightHit.Distance) ? LeftDir : RightDir;
    }
    return LeftDir;
}

void AOnigokkoCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    AOnigokkoGameMode* GM = Cast<AOnigokkoGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    if (!GM || GM->GetRoundState() != EOnigokkoRoundState::Playing)
    {
        bIsDashing = false;
        return;
    }

    if (!bIsOni)
    {
        if (APlayerController* PC = Cast<APlayerController>(GetController()))
        {
            FVector MoveDir = FVector::ZeroVector;
            if (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up))    { MoveDir.X += 1.0f; }
            if (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down))  { MoveDir.X -= 1.0f; }
            if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right)) { MoveDir.Y += 1.0f; }
            if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))  { MoveDir.Y -= 1.0f; }

            const bool bWantsDash = PC->IsInputKeyDown(EKeys::LeftShift)
                || PC->IsInputKeyDown(EKeys::RightShift)
                || PC->IsInputKeyDown(EKeys::SpaceBar);

            const bool bMoving = !MoveDir.IsNearlyZero();

            if (bWantsDash && bMoving && !bStaminaExhausted && CurrentStamina > 0.0f)
            {
                bIsDashing = true;
                CurrentStamina = FMath::Max(0.0f, CurrentStamina - StaminaDrainPerSec * DeltaTime);
                if (CurrentStamina <= 0.0f)
                {
                    bStaminaExhausted = true;
                    bIsDashing = false;
                }
            }
            else
            {
                bIsDashing = false;
                CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenPerSec * DeltaTime);
                if (bStaminaExhausted && CurrentStamina >= MaxStamina * 0.25f)
                {
                    bStaminaExhausted = false;
                }
            }

            GetCharacterMovement()->MaxWalkSpeed = bIsDashing ? RunnerDashSpeed : RunnerWalkSpeed;

            if (bMoving)
            {
                AddMovementInput(MoveDir.GetSafeNormal(), 1.0f);
            }
        }
    }
    else
    {
        // Final Rush speed boost in the last 15 seconds
        GetCharacterMovement()->MaxWalkSpeed = (GM->GetSurvivalTimeRemaining() <= 15.0f) ? OniRushSpeed : OniBaseSpeed;

        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
        if (PlayerPawn && PlayerPawn != this)
        {
            FVector Delta = PlayerPawn->GetActorLocation() - GetActorLocation();
            Delta.Z = 0.0f;
            if (Delta.Size() <= TagDistanceCm)
            {
                GM->NotifyRunnerCaught();
            }
            else
            {
                const FVector SteerDir = ComputeOniSteeringDirection(PlayerPawn->GetActorLocation());
                if (!SteerDir.IsNearlyZero())
                {
                    AddMovementInput(SteerDir, 1.0f);
                }
            }
        }
    }
}
