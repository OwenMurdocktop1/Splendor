#include "SplendorHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "SplendorGameMode.h"

namespace SplendorPalette
{
    const FLinearColor Table = FLinearColor(0.045f, 0.105f, 0.09f, 1.0f);
    const FLinearColor Felt = FLinearColor(0.075f, 0.19f, 0.145f, 1.0f);
    const FLinearColor Panel = FLinearColor(0.095f, 0.145f, 0.125f, 1.0f);
    const FLinearColor Ink = FLinearColor(0.08f, 0.105f, 0.095f, 1.0f);
    const FLinearColor Cream = FLinearColor(0.95f, 0.93f, 0.84f, 1.0f);
    const FLinearColor Gold = FLinearColor(0.9f, 0.65f, 0.16f, 1.0f);
    const FLinearColor Border = FLinearColor(0.5f, 0.72f, 0.59f, 0.75f);
}

void ASplendorHUD::DrawHUD()
{
    Super::DrawHUD();

    ASplendorGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASplendorGameMode>() : nullptr;
    if (GameMode == nullptr || Canvas == nullptr)
    {
        return;
    }

    const FSplendorUILayout Layout = FSplendorUILayout::Create(FVector2D(Canvas->SizeX, Canvas->SizeY));
    const float UiScale = FMath::Clamp(Layout.ScreenHeight / 720.0f, 0.56f, 1.0f);

    DrawRect(SplendorPalette::Table, 0.0f, 0.0f, Layout.ScreenWidth, Layout.ScreenHeight);
    DrawRect(SplendorPalette::Felt, 0.0f, Layout.HeaderHeight, Layout.ScreenWidth, Layout.ScreenHeight - Layout.HeaderHeight);

    DrawLabel(TEXT("SPLENDOR"), FVector2D(Layout.Margin, 14.0f), SplendorPalette::Cream, 1.55f * UiScale);
    DrawLabel(TEXT("MOBILE PROTOTYPE"), FVector2D(Layout.Margin, 43.0f * UiScale), SplendorPalette::Gold, 0.58f * UiScale);

    const FPlayerBoard& Player = GameMode->GetPlayerBoard();
    const FPlayerBoard& Rival = GameMode->GetRivalBoard();
    DrawLabel(FString::Printf(TEXT("YOU  %d"), Player.Score), FVector2D(Layout.ScreenWidth * 0.42f, 18.0f), SplendorPalette::Cream, 1.05f * UiScale);
    DrawLabel(FString::Printf(TEXT("RIVAL  %d"), Rival.Score), FVector2D(Layout.ScreenWidth * 0.54f, 18.0f), SplendorPalette::Cream, 1.05f * UiScale);

    const FUIRect NewGame = Layout.NewGameButton();
    DrawPanel(NewGame, FLinearColor(0.22f, 0.36f, 0.28f, 1.0f), SplendorPalette::Gold);
    DrawLabel(TEXT("NEW GAME"), FVector2D(NewGame.X + 14.0f, NewGame.Y + NewGame.H * 0.25f), SplendorPalette::Cream, 0.72f * UiScale);

    const FUIRect RivalPanel = {Layout.Margin, Layout.OpponentTop, Layout.ScreenWidth - Layout.Margin * 2.0f, Layout.OpponentHeight};
    DrawPanel(RivalPanel, SplendorPalette::Panel, SplendorPalette::Border);
    DrawLabel(TEXT("RIVAL"), FVector2D(RivalPanel.X + 12.0f, RivalPanel.Y + 8.0f), SplendorPalette::Gold, 0.76f * UiScale);
    DrawLabel(FString::Printf(TEXT("Gems  D:%d  S:%d  E:%d  R:%d  O:%d  G:%d"), Rival.Gems[0], Rival.Gems[1], Rival.Gems[2], Rival.Gems[3], Rival.Gems[4], Rival.Gems[5]), FVector2D(RivalPanel.X + 104.0f * UiScale, RivalPanel.Y + 8.0f), SplendorPalette::Cream, 0.62f * UiScale);
    DrawLabel(FString::Printf(TEXT("Bonuses  D:%d  S:%d  E:%d  R:%d  O:%d    Nobles: %d"), Rival.Bonuses[0], Rival.Bonuses[1], Rival.Bonuses[2], Rival.Bonuses[3], Rival.Bonuses[4], Rival.Nobles), FVector2D(RivalPanel.X + 104.0f * UiScale, RivalPanel.Y + RivalPanel.H * 0.52f), SplendorPalette::Cream, 0.60f * UiScale);

    const TArray<FDevelopmentCard>& Market = GameMode->GetMarket();
    for (int32 Slot = 0; Slot < 3; ++Slot)
    {
        if (Market.IsValidIndex(Slot))
        {
            DrawDevelopmentCard(Market[Slot], Layout.MarketCard(Slot), false);
        }
    }

    for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
    {
        DrawGemButton(*GameMode, Layout, Color);
    }

    const FUIRect Confirm = Layout.ConfirmButton();
    const FUIRect Clear = Layout.ClearButton();
    DrawPanel(Confirm, FLinearColor(0.13f, 0.40f, 0.28f, 1.0f), SplendorPalette::Gold);
    DrawPanel(Clear, FLinearColor(0.32f, 0.18f, 0.12f, 1.0f), FLinearColor(0.8f, 0.47f, 0.25f, 1.0f));
    DrawLabel(TEXT("TAKE"), FVector2D(Confirm.X + Confirm.W * 0.24f, Confirm.Y + Confirm.H * 0.21f), SplendorPalette::Cream, 0.78f * UiScale);
    DrawLabel(TEXT("CLEAR"), FVector2D(Clear.X + Clear.W * 0.17f, Clear.Y + Clear.H * 0.21f), SplendorPalette::Cream, 0.70f * UiScale);

    DrawPlayerSummary(*GameMode, Layout);

    const FString& Status = GameMode->GetStatusMessage();
    const float StatusY = FMath::Max(Layout.PlayerTop - 22.0f, Layout.GemsTop + Layout.GemsHeight + 2.0f);
    DrawLabel(Status, FVector2D(Layout.Margin, StatusY), GameMode->IsGameOver() ? SplendorPalette::Gold : SplendorPalette::Cream, 0.62f * UiScale);
}

void ASplendorHUD::DrawLabel(const FString& Text, const FVector2D& Position, const FLinearColor& Color, const float Scale)
{
    if (GEngine != nullptr)
    {
        DrawText(Text, Color, Position.X, Position.Y, GEngine->GetMediumFont(), Scale, false);
    }
}

void ASplendorHUD::DrawPanel(const FUIRect& Rect, const FLinearColor& Fill, const FLinearColor& Border)
{
    DrawRect(Fill, Rect.X, Rect.Y, Rect.W, Rect.H);
    DrawRect(Border, Rect.X, Rect.Y, Rect.W, 1.5f);
    DrawRect(Border, Rect.X, Rect.Y + Rect.H - 1.5f, Rect.W, 1.5f);
    DrawRect(Border, Rect.X, Rect.Y, 1.5f, Rect.H);
    DrawRect(Border, Rect.X + Rect.W - 1.5f, Rect.Y, 1.5f, Rect.H);
}

void ASplendorHUD::DrawDevelopmentCard(const FDevelopmentCard& Card, const FUIRect& Rect, const bool bReserved)
{
    const float UiScale = FMath::Clamp(Rect.H / 220.0f, 0.55f, 1.0f);
    const FLinearColor Background = Card.IsValid() ? GetTierColor(Card.Tier) : FLinearColor(0.22f, 0.24f, 0.23f, 1.0f);
    DrawPanel(Rect, Background, bReserved ? SplendorPalette::Gold : SplendorPalette::Border);

    if (!Card.IsValid())
    {
        DrawLabel(TEXT("Deck empty"), FVector2D(Rect.X + 12.0f, Rect.Y + 12.0f), SplendorPalette::Cream, 0.65f * UiScale);
        return;
    }

    const FUIRect GemBadge = {Rect.X + 10.0f, Rect.Y + 10.0f, 26.0f * UiScale, 26.0f * UiScale};
    DrawPanel(GemBadge, GetGemColor(Card.BonusColor), SplendorPalette::Ink);
    DrawLabel(SplendorRules::ColorShortName(Card.BonusColor), FVector2D(GemBadge.X + 8.0f * UiScale, GemBadge.Y + 3.0f * UiScale), SplendorPalette::Ink, 0.70f * UiScale);
    DrawLabel(FString::Printf(TEXT("TIER %d"), Card.Tier), FVector2D(Rect.X + 46.0f * UiScale, Rect.Y + 11.0f * UiScale), SplendorPalette::Ink, 0.55f * UiScale);
    DrawLabel(FString::Printf(TEXT("%d VP"), Card.Points), FVector2D(Rect.X + Rect.W - 52.0f * UiScale, Rect.Y + 11.0f * UiScale), SplendorPalette::Ink, 0.60f * UiScale);
    DrawLabel(Card.Name, FVector2D(Rect.X + 12.0f, Rect.Y + 46.0f * UiScale), SplendorPalette::Ink, 0.76f * UiScale);

    const float CostY = Rect.Y + FMath::Min(Rect.H * 0.50f, 94.0f * UiScale);
    const float CostGap = FMath::Max(3.0f, Rect.W * 0.012f);
    const float CostWidth = (Rect.W - 24.0f - CostGap * 4.0f) / 5.0f;
    for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
    {
        const float X = Rect.X + 12.0f + Color * (CostWidth + CostGap);
        DrawRect(GetGemColor(Color), X, CostY, CostWidth, 21.0f * UiScale);
        DrawLabel(FString::FromInt(Card.Cost[Color]), FVector2D(X + CostWidth * 0.42f, CostY + 2.0f * UiScale), SplendorPalette::Ink, 0.55f * UiScale);
    }

    if (!bReserved)
    {
        const FUIRect Buy = {Rect.X, Rect.Y + Rect.H - 42.0f, Rect.W, 19.0f};
        const FUIRect Reserve = {Rect.X, Rect.Y + Rect.H - 23.0f, Rect.W, 23.0f};
        DrawRect(FLinearColor(0.10f, 0.34f, 0.23f, 1.0f), Buy.X, Buy.Y, Buy.W, Buy.H);
        DrawRect(FLinearColor(0.30f, 0.23f, 0.12f, 1.0f), Reserve.X, Reserve.Y, Reserve.W, Reserve.H);
        DrawLabel(TEXT("BUY"), FVector2D(Buy.X + Buy.W * 0.43f, Buy.Y + 1.0f), SplendorPalette::Cream, 0.53f * UiScale);
        DrawLabel(TEXT("RESERVE"), FVector2D(Reserve.X + Reserve.W * 0.35f, Reserve.Y + 3.0f), SplendorPalette::Cream, 0.49f * UiScale);
    }
    else
    {
        const FUIRect Buy = {Rect.X, Rect.Y + Rect.H - 25.0f, Rect.W, 25.0f};
        DrawRect(FLinearColor(0.10f, 0.34f, 0.23f, 1.0f), Buy.X, Buy.Y, Buy.W, Buy.H);
        DrawLabel(TEXT("BUY RESERVED"), FVector2D(Buy.X + Buy.W * 0.30f, Buy.Y + 3.0f), SplendorPalette::Cream, 0.50f * UiScale);
    }
}

void ASplendorHUD::DrawGemButton(const ASplendorGameMode& GameMode, const FSplendorUILayout& Layout, const int32 Color)
{
    const FUIRect Rect = Layout.GemToken(Color);
    const int32 SelectionCount = GameMode.GetSelectedGemCount(Color);
    const FLinearColor Border = SelectionCount > 0 ? SplendorPalette::Cream : SplendorPalette::Ink;
    DrawPanel(Rect, GetGemColor(Color), Border);

    const float UiScale = FMath::Clamp(Rect.H / 74.0f, 0.6f, 1.0f);
    DrawLabel(SplendorRules::ColorName(Color), FVector2D(Rect.X + 8.0f, Rect.Y + 5.0f), SplendorPalette::Ink, 0.53f * UiScale);
    DrawLabel(FString::Printf(TEXT("BANK %d"), GameMode.GetBank()[Color]), FVector2D(Rect.X + 8.0f, Rect.Y + Rect.H * 0.38f), SplendorPalette::Ink, 0.52f * UiScale);
    DrawLabel(FString::Printf(TEXT("YOU %d"), GameMode.GetPlayerBoard().Gems[Color]), FVector2D(Rect.X + 8.0f, Rect.Y + Rect.H * 0.62f), SplendorPalette::Ink, 0.52f * UiScale);
    if (SelectionCount > 0)
    {
        DrawLabel(FString::Printf(TEXT("+%d"), SelectionCount), FVector2D(Rect.X + Rect.W - 28.0f, Rect.Y + 5.0f), SplendorPalette::Ink, 0.63f * UiScale);
    }
}

void ASplendorHUD::DrawPlayerSummary(const ASplendorGameMode& GameMode, const FSplendorUILayout& Layout)
{
    const FPlayerBoard& Player = GameMode.GetPlayerBoard();
    const FUIRect PlayerPanel = {Layout.Margin, Layout.PlayerTop, Layout.ScreenWidth - Layout.Margin * 2.0f, Layout.ScreenHeight - Layout.PlayerTop - Layout.Margin};
    DrawPanel(PlayerPanel, SplendorPalette::Panel, SplendorPalette::Border);

    const float UiScale = FMath::Clamp(Layout.ScreenHeight / 720.0f, 0.56f, 1.0f);
    DrawLabel(FString::Printf(TEXT("YOU  SCORE %d  NOBLES %d"), Player.Score, Player.Nobles), FVector2D(PlayerPanel.X + 12.0f, PlayerPanel.Y + 8.0f), SplendorPalette::Gold, 0.76f * UiScale);
    DrawLabel(FString::Printf(TEXT("TOKENS  D:%d S:%d E:%d R:%d O:%d G:%d"), Player.Gems[0], Player.Gems[1], Player.Gems[2], Player.Gems[3], Player.Gems[4], Player.Gems[5]), FVector2D(PlayerPanel.X + 214.0f * UiScale, PlayerPanel.Y + 8.0f), SplendorPalette::Cream, 0.59f * UiScale);
    DrawLabel(FString::Printf(TEXT("BONUSES  D:%d S:%d E:%d R:%d O:%d"), Player.Bonuses[0], Player.Bonuses[1], Player.Bonuses[2], Player.Bonuses[3], Player.Bonuses[4]), FVector2D(PlayerPanel.X + 214.0f * UiScale, PlayerPanel.Y + 28.0f * UiScale), SplendorPalette::Cream, 0.56f * UiScale);

    DrawLabel(TEXT("RESERVED"), FVector2D(PlayerPanel.X + 12.0f, Layout.ReservedCard(0).Y + 6.0f), SplendorPalette::Gold, 0.56f * UiScale);
    for (int32 Index = 0; Index < Player.Reserved.Num() && Index < 3; ++Index)
    {
        DrawDevelopmentCard(Player.Reserved[Index], Layout.ReservedCard(Index), true);
    }

    const TArray<FNobleTile>& Nobles = GameMode.GetNobles();
    float NobleY = Layout.ReservedCard(0).Y + 8.0f;
    for (const FNobleTile& Noble : Nobles)
    {
        DrawLabel(FString::Printf(TEXT("%s +%d"), *Noble.Name, Noble.Points), FVector2D(Layout.ScreenWidth * 0.67f, NobleY), SplendorPalette::Cream, 0.52f * UiScale);
        NobleY += 21.0f * UiScale;
    }
}

FLinearColor ASplendorHUD::GetGemColor(const int32 Color) const
{
    static const FLinearColor Colors[] =
    {
        FLinearColor(0.82f, 0.88f, 0.87f, 1.0f),
        FLinearColor(0.23f, 0.52f, 0.88f, 1.0f),
        FLinearColor(0.20f, 0.70f, 0.40f, 1.0f),
        FLinearColor(0.85f, 0.25f, 0.24f, 1.0f),
        FLinearColor(0.20f, 0.22f, 0.23f, 1.0f),
        FLinearColor(0.92f, 0.68f, 0.18f, 1.0f)
    };
    return (Color >= 0 && Color < SplendorRules::TokenCount) ? Colors[Color] : FLinearColor::White;
}

FLinearColor ASplendorHUD::GetTierColor(const int32 Tier) const
{
    switch (Tier)
    {
    case 1:
        return FLinearColor(0.82f, 0.91f, 0.83f, 1.0f);
    case 2:
        return FLinearColor(0.78f, 0.87f, 0.95f, 1.0f);
    default:
        return FLinearColor(0.94f, 0.82f, 0.70f, 1.0f);
    }
}
