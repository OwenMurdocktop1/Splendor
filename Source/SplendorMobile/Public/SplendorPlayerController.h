#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SplendorPlayerController.generated.h"

UCLASS()
class SPLENDORMOBILE_API ASplendorPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ASplendorPlayerController();

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    void OnTouchPressed(ETouchIndex::Type FingerIndex, FVector Location);
    void OnMousePressed();
    void HandleScreenPress(const FVector2D& Position);
};
