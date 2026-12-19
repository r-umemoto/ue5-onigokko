#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OnigokkoGameMode.generated.h"

class AOnigokkoCharacter;

UENUM(BlueprintType)
enum class EOnigokkoRoundState : uint8
{
    Countdown,
    Playing,
    Caught,
    Escaped
};

UCLASS()
class ONIGOKKO_API AOnigokkoGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AOnigokkoGameMode();

    virtual void Tick(float DeltaSeconds) override;

    EOnigokkoRoundState GetRoundState() const { return RoundState; }
    float GetCountdownRemaining() const { return CountdownRemaining; }
    float GetSurvivalTimeRemaining() const { return SurvivalTimeRemaining; }

    void NotifyRunnerCaught();
    void RestartRound();

protected:
    virtual void BeginPlay() override;

private:
    void BuildArena();
    void SpawnBoxGeometry(const FVector& Location, const FVector& Scale);
    void SpawnObstacle(UStaticMesh* Mesh, const FVector& Location, float YawDeg = 0.0f);

    UPROPERTY()
    TObjectPtr<UStaticMesh> PreloadedCubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> PreloadedCrateMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> PreloadedPillarMesh;

    UPROPERTY(EditAnywhere, Category = "Onigokko|Rules")
    float RoundDurationSeconds = 60.0f;

    UPROPERTY(EditAnywhere, Category = "Onigokko|Rules")
    float CountdownSeconds = 3.0f;

    EOnigokkoRoundState RoundState = EOnigokkoRoundState::Countdown;
    float CountdownRemaining = 3.0f;
    float SurvivalTimeRemaining = 60.0f;

    UPROPERTY()
    TObjectPtr<AOnigokkoCharacter> SpawnedOni;
};
