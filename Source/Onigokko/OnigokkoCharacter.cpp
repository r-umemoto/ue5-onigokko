#include "OnigokkoCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

AOnigokkoCharacter::AOnigokkoCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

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
    CameraBoom->TargetArmLength = 1200.0f;
    CameraBoom->SetRelativeRotation(FRotator(-55.0f, 0.0f, 0.0f));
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
}

void AOnigokkoCharacter::ApplyRoleVisuals()
{
    GetCharacterMovement()->MaxWalkSpeed = bIsOni ? OniMoveSpeed : RunnerMoveSpeed;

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

void AOnigokkoCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bRoundEnded)
    {
        return;
    }

    if (!bIsOni)
    {
        // Player Runner controls via direct WASD/Arrow keys (works without DefaultInput.ini)
        if (APlayerController* PC = Cast<APlayerController>(GetController()))
        {
            FVector MoveDir = FVector::ZeroVector;
            if (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up))    { MoveDir.X += 1.0f; }
            if (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down))  { MoveDir.X -= 1.0f; }
            if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right)) { MoveDir.Y += 1.0f; }
            if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))  { MoveDir.Y -= 1.0f; }

            if (!MoveDir.IsNearlyZero())
            {
                AddMovementInput(MoveDir.GetSafeNormal(), 1.0f);
            }
        }
    }
    else
    {
        // Simple Oni chaser AI pursuing the Player Runner
        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
        if (PlayerPawn && PlayerPawn != this)
        {
            FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
            ToPlayer.Z = 0.0f;
            const float Dist = ToPlayer.Size();

            if (Dist <= TagDistanceCm)
            {
                bRoundEnded = true;
                UE_LOG(LogTemp, Display, TEXT("[Onigokko] CAUGHT! Oni tagged the Runner!"));
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("CAUGHT! Oni tagged the Runner!"));
                }
            }
            else if (Dist > 1.0f)
            {
                AddMovementInput(ToPlayer / Dist, 1.0f);
            }
        }
    }
}
