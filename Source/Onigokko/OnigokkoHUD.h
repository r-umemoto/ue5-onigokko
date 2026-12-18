#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "OnigokkoHUD.generated.h"

UCLASS()
class ONIGOKKO_API AOnigokkoHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
