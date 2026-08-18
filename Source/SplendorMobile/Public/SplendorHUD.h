#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SplendorTypes.h"
#include "SplendorHUD.generated.h"

class ASplendorGameMode;

UCLASS()
class SPLENDORMOBILE_API ASplendorHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;

private:
    void DrawLabel(const FString& Text, const FVector2D& Position, const FLinearColor& Color, float Scale = 1.0f);
    void DrawPanel(const FUIRect& Rect, const FLinearColor& Fill, const FLinearColor& Border);
    void DrawDevelopmentCard(const FDevelopmentCard& Card, const FUIRect& Rect, bool bReserved);
    void DrawGemButton(const ASplendorGameMode& GameMode, const FSplendorUILayout& Layout, int32 Color);
    void DrawPlayerSummary(const ASplendorGameMode& GameMode, const FSplendorUILayout& Layout);
    FLinearColor GetGemColor(int32 Color) const;
    FLinearColor GetTierColor(int32 Tier) const;
};
