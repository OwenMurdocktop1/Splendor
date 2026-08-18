#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SplendorTypes.h"
#include "SplendorGameMode.generated.h"

UCLASS()
class SPLENDORMOBILE_API ASplendorGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ASplendorGameMode();

    virtual void BeginPlay() override;

    void ResetGame();
    void ToggleGemSelection(int32 Color);
    void ConfirmGemTake();
    void ClearGemSelection();
    void TryBuyMarketCard(int32 Slot);
    void TryReserveCard(int32 Slot);
    void TryBuyReservedCard(int32 Slot);

    const TArray<FDevelopmentCard>& GetMarket() const { return Market; }
    const FPlayerBoard& GetPlayerBoard() const { return Player; }
    const FPlayerBoard& GetRivalBoard() const { return Rival; }
    const TArray<FNobleTile>& GetNobles() const { return Nobles; }
    const TArray<int32>& GetBank() const { return Bank; }
    const FString& GetStatusMessage() const { return StatusMessage; }
    int32 GetSelectedGemCount(int32 Color) const;
    bool IsPlayerTurn() const { return bPlayerTurn && !bGameOver; }
    bool IsGameOver() const { return bGameOver; }

private:
    TArray<FDevelopmentCard> Market;
    TArray<TArray<FDevelopmentCard>> Decks;
    TArray<FNobleTile> Nobles;
    TArray<int32> Bank;
    TArray<int32> SelectedGems;
    FPlayerBoard Player;
    FPlayerBoard Rival;
    FRandomStream Random;
    FString StatusMessage;
    bool bPlayerTurn = true;
    bool bGameOver = false;

    void BuildDecks();
    void BuildNobles();
    FDevelopmentCard DrawCard(int32 Tier);
    bool CanAffordCard(const FPlayerBoard& Board, const FDevelopmentCard& Card) const;
    void PurchaseCard(FPlayerBoard& Board, const FDevelopmentCard& Card);
    void AwardEligibleNoble(FPlayerBoard& Board);
    void CompletePlayerAction(const FString& PlayerAction);
    FString ResolveRivalTurn();
    void FinishGame(const FString& Winner);
    bool IsLegalGemSelection() const;
};
