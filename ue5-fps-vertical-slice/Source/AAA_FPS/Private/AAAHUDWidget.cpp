#include "AAAHUDWidget.h"

#include "AAAPlayerCharacter.h"
#include "AAATrainingRunGameMode.h"
#include "AAAWeaponRifle.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

FText UAAAHUDWidget::GetAmmoText() const
{
    const AAAWeaponRifle* Rifle = FindRifle();
    if (!Rifle)
    {
        return FText::FromString(TEXT("AMMO -- / --"));
    }

    return FText::FromString(FString::Printf(
        TEXT("AMMO %d / %d"),
        Rifle->GetAmmoInMagazine(),
        Rifle->GetReserveAmmo()));
}

FText UAAAHUDWidget::GetScoreText() const
{
    const AAATrainingRunGameMode* TrainingGameMode = FindTrainingGameMode();
    const int32 Score = TrainingGameMode ? TrainingGameMode->GetScore() : 0;

    return FText::FromString(FString::Printf(TEXT("SCORE %d"), Score));
}

FText UAAAHUDWidget::GetTargetsText() const
{
    const AAATrainingRunGameMode* TrainingGameMode = FindTrainingGameMode();
    const int32 TargetsRemaining = TrainingGameMode ? TrainingGameMode->GetTargetsRemaining() : 0;

    return FText::FromString(FString::Printf(TEXT("TARGETS %d"), TargetsRemaining));
}

AAAWeaponRifle* UAAAHUDWidget::FindRifle() const
{
    const APlayerController* OwningPlayer = GetOwningPlayer();
    if (!OwningPlayer)
    {
        return nullptr;
    }

    const AAAPlayerCharacter* PlayerCharacter = Cast<AAAPlayerCharacter>(OwningPlayer->GetPawn());
    if (!PlayerCharacter)
    {
        return nullptr;
    }

    return PlayerCharacter->GetEquippedRifle();
}

AAATrainingRunGameMode* UAAAHUDWidget::FindTrainingGameMode() const
{
    return Cast<AAATrainingRunGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
}
