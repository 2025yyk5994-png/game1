#include "AAAWeaponRifle.h"

#include "AAATargetDummy.h"
#include "AAATrainingRunGameMode.h"
#include "CollisionQueryParams.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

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

bool AAAWeaponRifle::FireTraceFromView(const FVector& ViewLocation, const FRotator& ViewRotation, float TraceDistance)
{
    if (!TryConsumeRound())
    {
        return false;
    }

    const FVector TraceStart = ViewLocation;
    const FVector TraceEnd = TraceStart + ViewRotation.Vector() * TraceDistance;
    FVector TraceEndOrImpact = TraceEnd;
    bool bHit = false;

    UWorld* World = GetWorld();
    if (!World)
    {
        OnRoundFired(TraceStart, TraceEndOrImpact, bHit);
        return true;
    }

    AAATrainingRunGameMode* TrainingGameMode = World->GetAuthGameMode<AAATrainingRunGameMode>();
    if (TrainingGameMode)
    {
        TrainingGameMode->RegisterShotFired();
    }

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(AAAWeaponRifleFireTrace), true);
    QueryParams.AddIgnoredActor(this);

    if (AActor* WeaponOwner = GetOwner())
    {
        QueryParams.AddIgnoredActor(WeaponOwner);
    }

    FHitResult Hit;
    bHit = World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, QueryParams);
    if (bHit)
    {
        TraceEndOrImpact = Hit.ImpactPoint;

        if (TrainingGameMode)
        {
            if (AAATargetDummy* Target = Cast<AAATargetDummy>(Hit.GetActor()))
            {
                TrainingGameMode->RegisterTargetHitOnTarget(Target, EAAATargetHitZone::Torso);
            }
        }
    }

    OnRoundFired(TraceStart, TraceEndOrImpact, bHit);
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
