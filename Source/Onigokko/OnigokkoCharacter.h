#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OnigokkoCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class ONIGOKKO_API AOnigokkoCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOnigokkoCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko")
    bool bIsOni = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko")
    float RunnerMoveSpeed = 620.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko")
    float OniMoveSpeed = 540.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Onigokko")
    float TagDistanceCm = 120.0f;

    void ApplyRoleVisuals();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> VisualMesh;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    bool bRoundEnded = false;
};
