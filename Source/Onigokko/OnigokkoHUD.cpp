#include "OnigokkoHUD.h"
#include "OnigokkoCharacter.h"
#include "OnigokkoGameMode.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

void AOnigokkoHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;

    AOnigokkoGameMode* GM = Cast<AOnigokkoGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    AOnigokkoCharacter* PlayerChar = Cast<AOnigokkoCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

    // Top-center timer & status panel
    const float PanelW = 360.0f;
    const float PanelH = 74.0f;
    const float PanelX = (W - PanelW) * 0.5f;
    const float PanelY = 20.0f;
    DrawRect(FLinearColor(0.05f, 0.07f, 0.11f, 0.78f), PanelX, PanelY, PanelW, PanelH);

    if (GM)
    {
        FString HeaderText;
        FLinearColor HeaderColor = FLinearColor::White;

        switch (GM->GetRoundState())
        {
        case EOnigokkoRoundState::Countdown:
            HeaderText = FString::Printf(TEXT("READY... %d"), FMath::CeilToInt(GM->GetCountdownRemaining()));
            HeaderColor = FLinearColor(1.0f, 0.85f, 0.25f, 1.0f);
            break;
        case EOnigokkoRoundState::Playing:
            HeaderText = FString::Printf(TEXT("SURVIVE: %.1f s"), GM->GetSurvivalTimeRemaining());
            HeaderColor = (GM->GetSurvivalTimeRemaining() <= 15.0f)
                ? FLinearColor(1.0f, 0.35f, 0.35f, 1.0f)
                : FLinearColor(0.45f, 0.90f, 1.0f, 1.0f);
            break;
        case EOnigokkoRoundState::Caught:
            HeaderText = TEXT("CAUGHT! ONI WINS");
            HeaderColor = FLinearColor(1.0f, 0.25f, 0.25f, 1.0f);
            break;
        case EOnigokkoRoundState::Escaped:
            HeaderText = TEXT("ESCAPED! RUNNER WINS!");
            HeaderColor = FLinearColor(0.30f, 1.0f, 0.50f, 1.0f);
            break;
        }

        DrawText(HeaderText, HeaderColor, PanelX + 24.0f, PanelY + 14.0f, nullptr, 1.9f, false);

        if (GM->GetRoundState() == EOnigokkoRoundState::Playing && GM->GetSurvivalTimeRemaining() <= 15.0f)
        {
            DrawText(TEXT("FINAL RUSH! ONI SPEED UP!"), FLinearColor(1.0f, 0.45f, 0.2f, 1.0f), PanelX + 58.0f, PanelY + 46.0f, nullptr, 1.1f, false);
        }
        else if (GM->GetRoundState() == EOnigokkoRoundState::Caught || GM->GetRoundState() == EOnigokkoRoundState::Escaped)
        {
            DrawText(TEXT("Press [R] to Restart"), FLinearColor(0.9f, 0.92f, 0.96f, 1.0f), PanelX + 86.0f, PanelY + 46.0f, nullptr, 1.15f, false);
        }
    }

    // Bottom-left stamina bar
    if (PlayerChar)
    {
        const float BarW = 240.0f;
        const float BarH = 22.0f;
        const float BarX = 28.0f;
        const float BarY = H - 56.0f;
        const float Ratio = FMath::Clamp(PlayerChar->GetStaminaRatio(), 0.0f, 1.0f);

        DrawText(TEXT("STAMINA [SHIFT / SPACE: DASH]"), FLinearColor(0.85f, 0.9f, 1.0f, 1.0f), BarX, BarY - 22.0f, nullptr, 1.0f, false);
        DrawRect(FLinearColor(0.08f, 0.1f, 0.14f, 0.85f), BarX, BarY, BarW, BarH);
        FLinearColor FillColor = PlayerChar->IsDashing()
            ? FLinearColor(1.0f, 0.72f, 0.2f, 1.0f)
            : FLinearColor(0.25f, 0.78f, 1.0f, 1.0f);
        DrawRect(FillColor, BarX + 2.0f, BarY + 2.0f, (BarW - 4.0f) * Ratio, BarH - 4.0f);
    }

    // Bottom-right controls hint
    DrawText(TEXT("WASD / Arrows: Move   |   SHIFT / SPACE: Dash   |   R: Restart"),
             FLinearColor(0.85f, 0.88f, 0.94f, 0.9f),
             W - 470.0f, H - 42.0f, nullptr, 1.0f, false);
}
