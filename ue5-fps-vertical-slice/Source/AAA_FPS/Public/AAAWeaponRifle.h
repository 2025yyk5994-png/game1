#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AAAWeaponRifle.generated.h"

class USceneComponent;

UCLASS(Blueprintable)
class AAA_FPS_API AAAWeaponRifle : public AActor
{
    GENERATED_BODY()

public:
    AAAWeaponRifle();

    UFUNCTION(BlueprintCallable, Category = "Weapon|Ammo")
    void ConfigureAmmo(int32 InMagazineSize, int32 InReserveAmmo);

    UFUNCTION(BlueprintCallable, Category = "Weapon|Ammo")
    bool TryConsumeRound();

    UFUNCTION(BlueprintCallable, Category = "Weapon|Fire")
    bool FireTraceFromView(const FVector& ViewLocation, const FRotator& ViewRotation, float TraceDistance);

    UFUNCTION(BlueprintCallable, Category = "Weapon|Ammo")
    bool ReloadInstant();

    UFUNCTION(BlueprintPure, Category = "Weapon|Ammo")
    int32 GetAmmoInMagazine() const;

    UFUNCTION(BlueprintPure, Category = "Weapon|Ammo")
    int32 GetReserveAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon|Ammo")
    int32 GetMagazineSize() const;

protected:
    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon|Fire")
    void OnRoundFired(const FVector& TraceStart, const FVector& TraceEnd, bool bHit);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    TObjectPtr<USceneComponent> RootScene;

private:
    UPROPERTY(VisibleAnywhere, Category = "Weapon|Ammo")
    int32 MagazineSize = 30;

    UPROPERTY(VisibleAnywhere, Category = "Weapon|Ammo")
    int32 AmmoInMagazine = 30;

    UPROPERTY(VisibleAnywhere, Category = "Weapon|Ammo")
    int32 ReserveAmmo = 90;
};
