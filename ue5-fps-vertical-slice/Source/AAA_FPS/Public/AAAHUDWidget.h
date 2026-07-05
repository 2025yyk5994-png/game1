#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AAAHUDWidget.generated.h"

class AAAWeaponRifle;
class AAATrainingRunGameMode;

UCLASS()
class AAA_FPS_API UAAAHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "HUD")
    FText GetAmmoText() const;

    UFUNCTION(BlueprintPure, Category = "HUD")
    FText GetScoreText() const;

    UFUNCTION(BlueprintPure, Category = "HUD")
    FText GetTargetsText() const;

private:
    AAAWeaponRifle* FindRifle() const;
    AAATrainingRunGameMode* FindTrainingGameMode() const;
};
