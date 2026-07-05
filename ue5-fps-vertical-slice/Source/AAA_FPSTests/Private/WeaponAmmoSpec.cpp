#include "AAAWeaponRifle.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FWeaponAmmoSpec,
    "AAA_FPS.Weapon.AmmoAndReload",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FWeaponAmmoSpec::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    TestNotNull(TEXT("Transient world should be created"), World);
    if (!World)
    {
        return false;
    }

    AAAWeaponRifle* Rifle = World->SpawnActor<AAAWeaponRifle>();
    TestNotNull(TEXT("Rifle should spawn"), Rifle);
    if (!Rifle)
    {
        World->DestroyWorld(false);
        return false;
    }

    Rifle->ConfigureAmmo(3, 6);

    TestEqual(TEXT("ConfigureAmmo fills magazine"), Rifle->GetAmmoInMagazine(), 3);
    TestEqual(TEXT("ConfigureAmmo stores reserve"), Rifle->GetReserveAmmo(), 6);
    TestEqual(TEXT("ConfigureAmmo stores magazine size"), Rifle->GetMagazineSize(), 3);

    TestTrue(TEXT("First shot consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Second shot consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Third shot consumes a round"), Rifle->TryConsumeRound());
    TestFalse(TEXT("Empty magazine blocks firing"), Rifle->TryConsumeRound());
    TestEqual(TEXT("Empty magazine has no ammo"), Rifle->GetAmmoInMagazine(), 0);

    TestTrue(TEXT("Reload moves ammo from reserve"), Rifle->ReloadInstant());
    TestEqual(TEXT("Reload fills magazine"), Rifle->GetAmmoInMagazine(), 3);
    TestEqual(TEXT("Reload consumes reserve ammo"), Rifle->GetReserveAmmo(), 3);
    TestFalse(TEXT("Full magazine blocks reload"), Rifle->ReloadInstant());

    Rifle->ConfigureAmmo(5, 2);
    TestTrue(TEXT("Shot before partial reload consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Second shot before partial reload consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Third shot before partial reload consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Fourth shot before partial reload consumes a round"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Partial reserve reload succeeds"), Rifle->ReloadInstant());
    TestEqual(TEXT("Partial reserve reload loads available ammo"), Rifle->GetAmmoInMagazine(), 3);
    TestEqual(TEXT("Partial reserve reload empties reserve"), Rifle->GetReserveAmmo(), 0);

    Rifle->ConfigureAmmo(0, -4);
    TestEqual(TEXT("Invalid magazine size clamps to one"), Rifle->GetMagazineSize(), 1);
    TestEqual(TEXT("Clamped magazine starts full"), Rifle->GetAmmoInMagazine(), 1);
    TestEqual(TEXT("Negative reserve clamps to zero"), Rifle->GetReserveAmmo(), 0);
    TestTrue(TEXT("Single clamped round can fire"), Rifle->TryConsumeRound());
    TestFalse(TEXT("Empty reserve blocks reload"), Rifle->ReloadInstant());

    World->DestroyWorld(false);

    return true;
}
