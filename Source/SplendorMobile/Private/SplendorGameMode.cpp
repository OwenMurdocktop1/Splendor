#include "SplendorGameMode.h"

#include "SplendorHUD.h"
#include "SplendorPlayerController.h"

ASplendorGameMode::ASplendorGameMode()
{
    PlayerControllerClass = ASplendorPlayerController::StaticClass();
    HUDClass = ASplendorHUD::StaticClass();
    DefaultPawnClass = nullptr;
}

void ASplendorGameMode::BeginPlay()
{
    Super::BeginPlay();
    ResetGame();
}

void ASplendorGameMode::ResetGame()
{
    Random.Initialize(208701);
    Player = FPlayerBoard();
    Rival = FPlayerBoard();
    Bank.Init(SplendorRules::StartingBankPerColor, SplendorRules::TokenCount);
    SelectedGems.Reset();
    BuildDecks();
    BuildNobles();

    Market.SetNum(3);
    Market[0] = DrawCard(1);
    Market[1] = DrawCard(2);
    Market[2] = DrawCard(3);

    bPlayerTurn = true;
    bGameOver = false;
    StatusMessage = TEXT("Your turn: select gems, buy a card, or reserve a card.");
}

void ASplendorGameMode::BuildDecks()
{
    Decks.Empty();
    Decks.SetNum(3);

    auto AddCard = [this](const int32 Tier, const TCHAR* Name, const int32 Points, const int32 Bonus, std::initializer_list<int32> InitialCosts)
    {
        FDevelopmentCard Card;
        Card.Name = Name;
        Card.Tier = Tier;
        Card.Points = Points;
        Card.BonusColor = Bonus;
        Card.Cost.SetNumZeroed(SplendorRules::ColorCount);
        int32 CostIndex = 0;
        for (const int32 Value : InitialCosts)
        {
            if (CostIndex < SplendorRules::ColorCount)
            {
                Card.Cost[CostIndex++] = Value;
            }
        }
        Decks[Tier - 1].Add(Card);
    };

    AddCard(1, TEXT("Moon Mine"), 0, 0, {0, 1, 1, 1, 1});
    AddCard(1, TEXT("Blue Quay"), 0, 1, {1, 0, 1, 1, 1});
    AddCard(1, TEXT("Green Guild"), 0, 2, {1, 1, 0, 1, 1});
    AddCard(1, TEXT("Ruby Cart"), 0, 3, {1, 1, 1, 0, 1});
    AddCard(1, TEXT("Onyx Mill"), 0, 4, {1, 1, 1, 1, 0});
    AddCard(1, TEXT("Crystal Shop"), 1, 0, {0, 2, 2, 0, 0});
    AddCard(1, TEXT("Harbor House"), 1, 1, {0, 0, 2, 2, 0});
    AddCard(1, TEXT("Forest Hall"), 1, 2, {0, 0, 0, 2, 2});
    AddCard(1, TEXT("Scarlet Forge"), 1, 3, {2, 0, 0, 0, 2});
    AddCard(1, TEXT("Night Market"), 1, 4, {2, 2, 0, 0, 0});

    AddCard(2, TEXT("Diamond Embassy"), 2, 0, {0, 3, 2, 2, 1});
    AddCard(2, TEXT("Sapphire Port"), 2, 1, {1, 0, 3, 2, 2});
    AddCard(2, TEXT("Emerald Estate"), 2, 2, {2, 1, 0, 3, 2});
    AddCard(2, TEXT("Ruby Theatre"), 2, 3, {2, 2, 1, 0, 3});
    AddCard(2, TEXT("Onyx Archive"), 2, 4, {3, 2, 2, 1, 0});
    AddCard(2, TEXT("Glass Citadel"), 3, 0, {0, 4, 3, 0, 0});
    AddCard(2, TEXT("Tide Palace"), 3, 1, {0, 0, 4, 3, 0});
    AddCard(2, TEXT("Verdant Court"), 3, 2, {0, 0, 0, 4, 3});

    AddCard(3, TEXT("Royal Treasury"), 4, 0, {0, 5, 3, 3, 3});
    AddCard(3, TEXT("Azure Crown"), 4, 1, {3, 0, 5, 3, 3});
    AddCard(3, TEXT("Jade Palace"), 4, 2, {3, 3, 0, 5, 3});
    AddCard(3, TEXT("Scarlet Keep"), 4, 3, {3, 3, 3, 0, 5});
    AddCard(3, TEXT("Black Observatory"), 4, 4, {5, 3, 3, 3, 0});
    AddCard(3, TEXT("Imperial Mint"), 5, 0, {0, 7, 3, 0, 0});
    AddCard(3, TEXT("Ocean Throne"), 5, 1, {0, 0, 7, 3, 0});

    for (TArray<FDevelopmentCard>& Deck : Decks)
    {
        for (int32 Index = Deck.Num() - 1; Index > 0; --Index)
        {
            Deck.Swap(Index, Random.RandRange(0, Index));
        }
    }
}

void ASplendorGameMode::BuildNobles()
{
    Nobles.Reset();
    auto AddNoble = [this](const TCHAR* Name, std::initializer_list<int32> InitialRequirements)
    {
        FNobleTile Noble;
        Noble.Name = Name;
        Noble.Requirement.SetNumZeroed(SplendorRules::ColorCount);
        int32 RequirementIndex = 0;
        for (const int32 Value : InitialRequirements)
        {
            if (RequirementIndex < SplendorRules::ColorCount)
            {
                Noble.Requirement[RequirementIndex++] = Value;
            }
        }
        Nobles.Add(Noble);
    };

    AddNoble(TEXT("Duchess of Light"), {3, 3, 3, 0, 0});
    AddNoble(TEXT("Sea Baron"), {0, 3, 3, 3, 0});
    AddNoble(TEXT("Forest Count"), {0, 0, 3, 3, 3});
}

FDevelopmentCard ASplendorGameMode::DrawCard(const int32 Tier)
{
    if (Tier < 1 || Tier > Decks.Num() || Decks[Tier - 1].IsEmpty())
    {
        return FDevelopmentCard();
    }

    return Decks[Tier - 1].Pop(EAllowShrinking::No);
}

int32 ASplendorGameMode::GetSelectedGemCount(const int32 Color) const
{
    int32 Count = 0;
    for (const int32 SelectedColor : SelectedGems)
    {
        if (SelectedColor == Color)
        {
            ++Count;
        }
    }
    return Count;
}

void ASplendorGameMode::ToggleGemSelection(const int32 Color)
{
    if (!IsPlayerTurn() || Color < 0 || Color >= SplendorRules::ColorCount)
    {
        return;
    }

    const int32 Existing = GetSelectedGemCount(Color);
    if (Existing > 0 && !(SelectedGems.Num() == 1 && SelectedGems[0] == Color))
    {
        SelectedGems.RemoveSingle(Color);
        StatusMessage = FString::Printf(TEXT("Removed %s from selection."), *SplendorRules::ColorName(Color));
        return;
    }

    if (Player.TotalGems() + SelectedGems.Num() >= SplendorRules::HandLimit)
    {
        StatusMessage = TEXT("You cannot hold more than 10 gem tokens in this prototype.");
        return;
    }

    if (SelectedGems.Num() == 0)
    {
        if (Bank[Color] > 0)
        {
            SelectedGems.Add(Color);
            StatusMessage = FString::Printf(TEXT("Selected %s. Choose two matching or three different gems."), *SplendorRules::ColorName(Color));
        }
        return;
    }

    if (SelectedGems.Num() == 1 && SelectedGems[0] == Color)
    {
        if (Bank[Color] >= 4)
        {
            SelectedGems.Add(Color);
            StatusMessage = FString::Printf(TEXT("Selected two %s gems."), *SplendorRules::ColorName(Color));
        }
        else
        {
            StatusMessage = TEXT("Two matching gems require at least four tokens in the bank.");
        }
        return;
    }

    if (Existing == 0 && SelectedGems.Num() < 3 && Bank[Color] > 0)
    {
        SelectedGems.Add(Color);
        StatusMessage = TEXT("Gem selected.");
    }
}

bool ASplendorGameMode::IsLegalGemSelection() const
{
    if (SelectedGems.Num() == 3)
    {
        return GetSelectedGemCount(SelectedGems[0]) == 1 && GetSelectedGemCount(SelectedGems[1]) == 1 && GetSelectedGemCount(SelectedGems[2]) == 1;
    }

    return SelectedGems.Num() == 2 && SelectedGems[0] == SelectedGems[1] && Bank[SelectedGems[0]] >= 4;
}

void ASplendorGameMode::ConfirmGemTake()
{
    if (!IsPlayerTurn())
    {
        return;
    }

    if (!IsLegalGemSelection())
    {
        StatusMessage = TEXT("Take exactly three different gems or two matching gems.");
        return;
    }

    for (const int32 Color : SelectedGems)
    {
        --Bank[Color];
        ++Player.Gems[Color];
    }

    const FString Action = TEXT("You took gem tokens.");
    SelectedGems.Reset();
    CompletePlayerAction(Action);
}

void ASplendorGameMode::ClearGemSelection()
{
    if (!IsPlayerTurn())
    {
        return;
    }

    SelectedGems.Reset();
    StatusMessage = TEXT("Gem selection cleared.");
}

bool ASplendorGameMode::CanAffordCard(const FPlayerBoard& Board, const FDevelopmentCard& Card) const
{
    if (!Card.IsValid())
    {
        return false;
    }

    int32 GoldNeeded = 0;
    for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
    {
        const int32 EffectiveCost = FMath::Max(0, Card.Cost[Color] - Board.Bonuses[Color]);
        GoldNeeded += FMath::Max(0, EffectiveCost - Board.Gems[Color]);
    }
    return Board.Gems[SplendorRules::ColorIndex(EGemColor::Gold)] >= GoldNeeded;
}

void ASplendorGameMode::PurchaseCard(FPlayerBoard& Board, const FDevelopmentCard& Card)
{
    for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
    {
        int32 Remaining = FMath::Max(0, Card.Cost[Color] - Board.Bonuses[Color]);
        const int32 ColoredSpent = FMath::Min(Remaining, Board.Gems[Color]);
        Board.Gems[Color] -= ColoredSpent;
        Bank[Color] += ColoredSpent;
        Remaining -= ColoredSpent;

        if (Remaining > 0)
        {
            const int32 GoldIndex = SplendorRules::ColorIndex(EGemColor::Gold);
            Board.Gems[GoldIndex] -= Remaining;
            Bank[GoldIndex] += Remaining;
        }
    }

    ++Board.Bonuses[Card.BonusColor];
    Board.Score += Card.Points;
}

void ASplendorGameMode::AwardEligibleNoble(FPlayerBoard& Board)
{
    for (int32 NobleIndex = 0; NobleIndex < Nobles.Num(); ++NobleIndex)
    {
        const FNobleTile& Noble = Nobles[NobleIndex];
        bool bEligible = true;
        for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
        {
            if (Board.Bonuses[Color] < Noble.Requirement[Color])
            {
                bEligible = false;
                break;
            }
        }

        if (bEligible)
        {
            Board.Score += Noble.Points;
            ++Board.Nobles;
            Nobles.RemoveAt(NobleIndex);
            return;
        }
    }
}

void ASplendorGameMode::TryBuyMarketCard(const int32 Slot)
{
    if (!IsPlayerTurn() || !Market.IsValidIndex(Slot) || !Market[Slot].IsValid())
    {
        return;
    }

    const FDevelopmentCard Card = Market[Slot];
    if (!CanAffordCard(Player, Card))
    {
        StatusMessage = TEXT("You do not have enough gems or gold to buy that card.");
        return;
    }

    PurchaseCard(Player, Card);
    Market[Slot] = DrawCard(Card.Tier);
    AwardEligibleNoble(Player);
    CompletePlayerAction(FString::Printf(TEXT("You bought %s."), *Card.Name));
}

void ASplendorGameMode::TryReserveCard(const int32 Slot)
{
    if (!IsPlayerTurn() || !Market.IsValidIndex(Slot) || !Market[Slot].IsValid())
    {
        return;
    }

    if (Player.Reserved.Num() >= 3)
    {
        StatusMessage = TEXT("You can reserve at most three development cards.");
        return;
    }

    const FDevelopmentCard Card = Market[Slot];
    Player.Reserved.Add(Card);
    Market[Slot] = DrawCard(Card.Tier);

    const int32 GoldIndex = SplendorRules::ColorIndex(EGemColor::Gold);
    if (Bank[GoldIndex] > 0 && Player.TotalGems() < SplendorRules::HandLimit)
    {
        --Bank[GoldIndex];
        ++Player.Gems[GoldIndex];
    }

    CompletePlayerAction(FString::Printf(TEXT("You reserved %s."), *Card.Name));
}

void ASplendorGameMode::TryBuyReservedCard(const int32 Slot)
{
    if (!IsPlayerTurn() || !Player.Reserved.IsValidIndex(Slot))
    {
        return;
    }

    const FDevelopmentCard Card = Player.Reserved[Slot];
    if (!CanAffordCard(Player, Card))
    {
        StatusMessage = TEXT("You do not have enough gems or gold to buy that reserved card.");
        return;
    }

    Player.Reserved.RemoveAt(Slot);
    PurchaseCard(Player, Card);
    AwardEligibleNoble(Player);
    CompletePlayerAction(FString::Printf(TEXT("You bought reserved %s."), *Card.Name));
}

void ASplendorGameMode::CompletePlayerAction(const FString& PlayerAction)
{
    if (Player.Score >= SplendorRules::WinningScore)
    {
        FinishGame(TEXT("You"));
        return;
    }

    bPlayerTurn = false;
    const FString RivalAction = ResolveRivalTurn();
    if (Rival.Score >= SplendorRules::WinningScore)
    {
        FinishGame(TEXT("Rival"));
        return;
    }

    bPlayerTurn = true;
    StatusMessage = PlayerAction + TEXT("  ") + RivalAction + TEXT(" Your turn.");
}

FString ASplendorGameMode::ResolveRivalTurn()
{
    int32 BestSlot = INDEX_NONE;
    int32 BestScore = -1;
    for (int32 Slot = 0; Slot < Market.Num(); ++Slot)
    {
        if (CanAffordCard(Rival, Market[Slot]) && Market[Slot].Points > BestScore)
        {
            BestSlot = Slot;
            BestScore = Market[Slot].Points;
        }
    }

    if (BestSlot != INDEX_NONE)
    {
        const FDevelopmentCard Card = Market[BestSlot];
        PurchaseCard(Rival, Card);
        Market[BestSlot] = DrawCard(Card.Tier);
        AwardEligibleNoble(Rival);
        return FString::Printf(TEXT("Rival bought %s."), *Card.Name);
    }

    int32 Taken = 0;
    for (int32 Color = 0; Color < SplendorRules::ColorCount && Taken < 3; ++Color)
    {
        if (Bank[Color] > 0 && Rival.TotalGems() < SplendorRules::HandLimit)
        {
            --Bank[Color];
            ++Rival.Gems[Color];
            ++Taken;
        }
    }

    return Taken > 0 ? TEXT("Rival took gem tokens.") : TEXT("Rival could not take gems.");
}

void ASplendorGameMode::FinishGame(const FString& Winner)
{
    bGameOver = true;
    bPlayerTurn = false;
    SelectedGems.Reset();
    StatusMessage = FString::Printf(TEXT("%s reached %d points and wins. Tap NEW GAME to play again."), *Winner, SplendorRules::WinningScore);
}
