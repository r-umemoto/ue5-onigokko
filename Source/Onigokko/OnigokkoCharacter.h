#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OnigokkoCharacter.generated.h"

class UAnimSequence;
class UCameraComponent;
class USkeletalMesh;
class USpringArmComponent;
class UStaticMeshComponent;

UENUM()
enum class EOnigokkoAnimState : uint8
{
    None,
    Idle,
    Run
};

UCLASS()
class ONIGOKKO_API AOnigokkoCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOnigokkoCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko")
    bool bIsOni = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Movement")
    float RunnerWalkSpeed = 580.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Movement")
    float RunnerDashSpeed = 920.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Movement")
    float OniBaseSpeed = 540.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Movement")
    float OniRushSpeed = 660.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Rules")
    float TagDistanceCm = 120.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Stamina")
    float MaxStamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Stamina")
    float StaminaDrainPerSec = 42.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Stamina")
    float StaminaRegenPerSec = 24.0f;

    // Toggle off when switching VisualMesh to a rigged SkeletalMesh with Run/Idle animations
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|ProceduralAnim")
    bool bEnableProceduralBounce = true;

    // glTF front (+Z) imports facing UE +Y; -90 deg aligns mesh front with UE Character forward (+X)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko|Visual")
    float MeshYawOffsetDeg = -90.0f;

    void ApplyRoleVisuals();
    void ResetRoundState();

    float GetStaminaRatio() const { return MaxStamina > 0.0f ? (CurrentStamina / MaxStamina) : 0.0f; }
    bool IsDashing() const { return bIsDashing; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

private:
    FVector ComputeOniSteeringDirection(const FVector& TargetLocation) const;
    void UpdateProceduralMotion(float DeltaTime, bool bIsFinalRush);

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> VisualMesh;

    UPROPERTY()
    TObjectPtr<USkeletalMesh> PreloadedOniSkelMesh;

    UPROPERTY()
    TObjectPtr<USkeletalMesh> PreloadedRunnerSkelMesh;

    UPROPERTY()
    TObjectPtr<UAnimSequence> PreloadedOniIdleAnim;

    UPROPERTY()
    TObjectPtr<UAnimSequence> PreloadedOniRunAnim;

    UPROPERTY()
    TObjectPtr<UAnimSequence> PreloadedRunnerIdleAnim;

    UPROPERTY()
    TObjectPtr<UAnimSequence> PreloadedRunnerRunAnim;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    float CurrentStamina = 100.0f;
    bool bIsDashing = false;
    bool bStaminaExhausted = false;
    bool bUsingSkeletalMesh = false;
    EOnigokkoAnimState ActiveAnimState = EOnigokkoAnimState::None;
    float AnimPhase = 0.0f;
    FRotator CurrentVisualRot = FRotator::ZeroRotator;
    float CurrentVisualZOffset = 0.0f;
};
