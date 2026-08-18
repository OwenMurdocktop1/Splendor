#include "SplendorPlayerController.h"

#include "InputCoreTypes.h"
#include "SplendorGameMode.h"
#include "SplendorTypes.h"

ASplendorPlayerController::ASplendorPlayerController()
{
    bShowMouseCursor = true;
    bEnableClickEvents = true;
    bEnableTouchEvents = true;
}

void ASplendorPlayerController::BeginPlay()
{
    Super::BeginPlay();
    SetInputMode(FInputModeGameOnly());
}

void ASplendorPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    InputComponent->BindTouch(IE_Pressed, this, &ASplendorPlayerController::OnTouchPressed);
    InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ASplendorPlayerController::OnMousePressed);
}

void ASplendorPlayerController::OnTouchPressed(const ETouchIndex::Type FingerIndex, const FVector Location)
{
    HandleScreenPress(FVector2D(Location.X, Location.Y));
}

void ASplendorPlayerController::OnMousePressed()
{
    float MouseX = 0.0f;
    float MouseY = 0.0f;
    if (GetMousePosition(MouseX, MouseY))
    {
        HandleScreenPress(FVector2D(MouseX, MouseY));
    }
}

void ASplendorPlayerController::HandleScreenPress(const FVector2D& Position)
{
    ASplendorGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ASplendorGameMode>() : nullptr;
    if (GameMode == nullptr)
    {
        return;
    }

    int32 SizeX = 0;
    int32 SizeY = 0;
    GetViewportSize(SizeX, SizeY);
    const FSplendorUILayout Layout = FSplendorUILayout::Create(FVector2D(SizeX, SizeY));

    if (Layout.NewGameButton().Contains(Position))
    {
        GameMode->ResetGame();
        return;
    }

    if (!GameMode->IsPlayerTurn())
    {
        return;
    }

    for (int32 Color = 0; Color < SplendorRules::ColorCount; ++Color)
    {
        if (Layout.GemToken(Color).Contains(Position))
        {
            GameMode->ToggleGemSelection(Color);
            return;
        }
    }

    if (Layout.ConfirmButton().Contains(Position))
    {
        GameMode->ConfirmGemTake();
        return;
    }

    if (Layout.ClearButton().Contains(Position))
    {
        GameMode->ClearGemSelection();
        return;
    }

    for (int32 Slot = 0; Slot < 3; ++Slot)
    {
        if (Layout.MarketReserve(Slot).Contains(Position))
        {
            GameMode->TryReserveCard(Slot);
            return;
        }

        if (Layout.MarketCard(Slot).Contains(Position))
        {
            GameMode->TryBuyMarketCard(Slot);
            return;
        }
    }

    const FPlayerBoard& PlayerBoard = GameMode->GetPlayerBoard();
    for (int32 Slot = 0; Slot < PlayerBoard.Reserved.Num() && Slot < 3; ++Slot)
    {
        if (Layout.ReservedCard(Slot).Contains(Position))
        {
            GameMode->TryBuyReservedCard(Slot);
            return;
        }
    }
}
