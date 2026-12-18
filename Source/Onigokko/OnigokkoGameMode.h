#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OnigokkoGameMode.generated.h"

UCLASS()
class ONIGOKKO_API AOnigokkoGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AOnigokkoGameMode();

protected:
    virtual void BeginPlay() override;

private:
    void SpawnObstacle(const TCHAR* MeshPath, const FVector& Location);
};
