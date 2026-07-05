#include "AAAWeaponRifle.h"

#include "Components/SceneComponent.h"

AAAWeaponRifle::AAAWeaponRifle()
{
    PrimaryActorTick.bCanEverTick = false;

    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    SetRootComponent(RootScene);
}

void AAAWeaponRifle::ConfigureAmmo(int32 InMagazineSize, int32 InReserveAmmo)
{
    MagazineSize = FMath::Max(1, InMagazineSize);
    AmmoInMagazine = MagazineSize;
    ReserveAmmo = FMath::Max(0, InReserveAmmo);
}

bool AAAWeaponRifle::TryConsumeRound()
{
    if (AmmoInMagazine <= 0)
    {
        return false;
    }

    --AmmoInMagazine;
    return true;
}

bool AAAWeaponRifle::ReloadInstant()
{
    if (AmmoInMagazine >= MagazineSize || ReserveAmmo <= 0)
    {
        return false;
    }

    const int32 MissingAmmo = MagazineSize - AmmoInMagazine;
    const int32 AmmoToLoad = FMath::Min(MissingAmmo, ReserveAmmo);
    if (AmmoToLoad <= 0)
    {
        return false;
    }

    AmmoInMagazine += AmmoToLoad;
    ReserveAmmo -= AmmoToLoad;
    return true;
}

int32 AAAWeaponRifle::GetAmmoInMagazine() const
{
    return AmmoInMagazine;
}

int32 AAAWeaponRifle::GetReserveAmmo() const
{
    return ReserveAmmo;
}

int32 AAAWeaponRifle::GetMagazineSize() const
{
    return MagazineSize;
}
