#pragma once

#include "CoreMinimal.h"
#include "SplendorTypes.generated.h"

UENUM(BlueprintType)
enum class EGemColor : uint8
{
    Diamond = 0,
    Sapphire,
    Emerald,
    Ruby,
    Onyx,
    Gold,
    Count UMETA(Hidden)
};

namespace SplendorRules
{
    constexpr int32 ColorCount = 5;
    constexpr int32 TokenCount = 6;
    constexpr int32 StartingBankPerColor = 4;
    constexpr int32 HandLimit = 10;
    constexpr int32 WinningScore = 15;

    inline int32 ColorIndex(const EGemColor Color)
    {
        return static_cast<int32>(Color);
    }

    inline FString ColorName(const int32 Color)
    {
        static const TCHAR* Names[] = {TEXT("Diamond"), TEXT("Sapphire"), TEXT("Emerald"), TEXT("Ruby"), TEXT("Onyx"), TEXT("Gold")};
        return (Color >= 0 && Color < TokenCount) ? FString(Names[Color]) : FString(TEXT("-"));
    }

    inline FString ColorShortName(const int32 Color)
    {
        static const TCHAR* Names[] = {TEXT("D"), TEXT("S"), TEXT("E"), TEXT("R"), TEXT("O"), TEXT("G")};
        return (Color >= 0 && Color < TokenCount) ? FString(Names[Color]) : FString(TEXT("-"));
    }
}

struct FDevelopmentCard
{
    FString Name;
    int32 Tier = 1;
    int32 Points = 0;
    int32 BonusColor = 0;
    TArray<int32> Cost;

    bool IsValid() const
    {
        return !Name.IsEmpty();
    }
};

struct FNobleTile
{
    FString Name;
    int32 Points = 3;
    TArray<int32> Requirement;
};

struct FPlayerBoard
{
    int32 Score = 0;
    int32 Gems[SplendorRules::TokenCount] = {0, 0, 0, 0, 0, 0};
    int32 Bonuses[SplendorRules::ColorCount] = {0, 0, 0, 0, 0};
    TArray<FDevelopmentCard> Reserved;
    int32 Nobles = 0;

    int32 TotalGems() const
    {
        int32 Total = 0;
        for (int32 Index = 0; Index < SplendorRules::TokenCount; ++Index)
        {
            Total += Gems[Index];
        }
        return Total;
    }
};

struct FUIRect
{
    float X = 0.0f;
    float Y = 0.0f;
    float W = 0.0f;
    float H = 0.0f;

    bool Contains(const FVector2D& Point) const
    {
        return Point.X >= X && Point.X <= X + W && Point.Y >= Y && Point.Y <= Y + H;
    }
};

struct FSplendorUILayout
{
    float ScreenWidth = 1280.0f;
    float ScreenHeight = 720.0f;
    float Margin = 24.0f;
    float HeaderHeight = 68.0f;
    float OpponentTop = 76.0f;
    float OpponentHeight = 58.0f;
    float MarketTop = 142.0f;
    float MarketHeight = 218.0f;
    float GemsTop = 368.0f;
    float GemsHeight = 74.0f;
    float PlayerTop = 450.0f;

    static FSplendorUILayout Create(const FVector2D& Viewport)
    {
        FSplendorUILayout Layout;
        Layout.ScreenWidth = FMath::Max(320.0f, Viewport.X);
        Layout.ScreenHeight = FMath::Max(240.0f, Viewport.Y);
        Layout.Margin = FMath::Clamp(Layout.ScreenWidth * 0.018f, 12.0f, 30.0f);
        Layout.HeaderHeight = FMath::Clamp(Layout.ScreenHeight * 0.10f, 48.0f, 78.0f);
        Layout.OpponentTop = Layout.HeaderHeight + 6.0f;
        Layout.OpponentHeight = FMath::Clamp(Layout.ScreenHeight * 0.09f, 42.0f, 66.0f);
        Layout.MarketTop = Layout.OpponentTop + Layout.OpponentHeight + 7.0f;
        Layout.MarketHeight = FMath::Clamp(Layout.ScreenHeight * 0.30f, 132.0f, 232.0f);
        Layout.GemsTop = Layout.MarketTop + Layout.MarketHeight + 8.0f;
        Layout.GemsHeight = FMath::Clamp(Layout.ScreenHeight * 0.105f, 52.0f, 82.0f);
        Layout.PlayerTop = Layout.GemsTop + Layout.GemsHeight + 8.0f;
        return Layout;
    }

    float CardGap() const
    {
        return FMath::Max(8.0f, Margin * 0.55f);
    }

    float CardWidth() const
    {
        return (ScreenWidth - (Margin * 2.0f) - (CardGap() * 2.0f)) / 3.0f;
    }

    FUIRect MarketCard(const int32 Slot) const
    {
        return {Margin + Slot * (CardWidth() + CardGap()), MarketTop, CardWidth(), MarketHeight};
    }

    FUIRect MarketBuy(const int32 Slot) const
    {
        const FUIRect Card = MarketCard(Slot);
        return {Card.X, Card.Y + Card.H - 42.0f, Card.W, 42.0f};
    }

    FUIRect MarketReserve(const int32 Slot) const
    {
        const FUIRect Card = MarketCard(Slot);
        return {Card.X, Card.Y + Card.H - 23.0f, Card.W, 23.0f};
    }

    FUIRect GemToken(const int32 Color) const
    {
        const float AreaWidth = FMath::Min(ScreenWidth * 0.64f, ScreenWidth - Margin * 2.0f);
        const float Gap = FMath::Max(5.0f, Margin * 0.28f);
        const float Width = (AreaWidth - Gap * 4.0f) / 5.0f;
        return {Margin + Color * (Width + Gap), GemsTop, Width, GemsHeight};
    }

    FUIRect ConfirmButton() const
    {
        return {ScreenWidth * 0.68f, GemsTop, ScreenWidth * 0.14f, GemsHeight};
    }

    FUIRect ClearButton() const
    {
        return {ScreenWidth * 0.84f, GemsTop, ScreenWidth * 0.14f, GemsHeight};
    }

    FUIRect NewGameButton() const
    {
        return {ScreenWidth - Margin - 132.0f, 16.0f, 132.0f, HeaderHeight - 26.0f};
    }

    FUIRect ReservedCard(const int32 Index) const
    {
        const float Top = PlayerTop + FMath::Min(44.0f, ScreenHeight * 0.055f);
        const float Gap = FMath::Max(6.0f, Margin * 0.4f);
        const float LabelWidth = FMath::Clamp(ScreenWidth * 0.10f, 70.0f, 100.0f);
        const float Left = Margin + LabelWidth;
        const float Right = ScreenWidth * 0.64f;
        const float Width = FMath::Max(40.0f, (Right - Left - Gap * 2.0f) / 3.0f);
        const float Height = FMath::Max(48.0f, FMath::Min(ScreenHeight * 0.17f, ScreenHeight - Top - Margin));
        return {Left + Index * (Width + Gap), Top, Width, Height};
    }
};
