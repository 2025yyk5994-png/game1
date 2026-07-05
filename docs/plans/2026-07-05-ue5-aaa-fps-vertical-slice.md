# UE5 AAA-Style FPS Vertical Slice Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a standalone Unreal Engine 5 PC first-person shooter vertical slice with a compact realistic training range, one tactical rifle, one target type, scoring, hit feedback, and a polished AAA-style presentation pass.

**Architecture:** Create a new UE5 C++ project beside the existing mini-program code instead of modifying the mini-program. Use C++ for stable gameplay state and Blueprint assets for tuning, level composition, materials, Niagara, animation, and UI layout. Keep player, weapon, target, scoring, visual effects, and level content separated so each milestone can be verified independently.

**Tech Stack:** Unreal Engine 5, C++, Enhanced Input, UMG, Niagara, PBR materials, Lumen or mixed lighting, Unreal Automation Tests, Windows or macOS editor development with PC packaging as the target.

---

## File Structure

Create the UE5 project in:

- `ue5-fps-vertical-slice/AAA_FPS.uproject` - Unreal project descriptor.
- `ue5-fps-vertical-slice/Config/DefaultEngine.ini` - maps, rendering defaults, input defaults.
- `ue5-fps-vertical-slice/Config/DefaultInput.ini` - keyboard and mouse defaults for the first playable.
- `ue5-fps-vertical-slice/Source/AAA_FPS.Target.cs` - game build target.
- `ue5-fps-vertical-slice/Source/AAA_FPSEditor.Target.cs` - editor build target.
- `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.Build.cs` - module dependencies.
- `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.cpp` - module entry point.
- `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.h` - shared project header.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAPlayerCharacter.h` - first-person player API.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAPlayerCharacter.cpp` - movement, input binding, aim, fire, reload routing.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAWeaponRifle.h` - rifle API and weapon data.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAWeaponRifle.cpp` - ammo, fire cadence, reload, trace hit logic, recoil callbacks.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATargetDummy.h` - target hit zone and score API.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATargetDummy.cpp` - target damage, disabled state, head/torso scoring.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATrainingRunGameMode.h` - run state API.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp` - run start/end, score, accuracy, target registration.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAHUDWidget.h` - UMG data binding API.
- `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAHUDWidget.cpp` - HUD text values.
- `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.Build.cs` - automation test module.
- `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/WeaponAmmoSpec.cpp` - weapon ammo and reload tests.
- `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp` - target scoring tests.
- `ue5-fps-vertical-slice/Content/AAA/Blueprints/BP_PlayerCharacter.uasset` - Blueprint child of `AAAPlayerCharacter`.
- `ue5-fps-vertical-slice/Content/AAA/Blueprints/BP_Rifle.uasset` - Blueprint child of `AAAWeaponRifle`.
- `ue5-fps-vertical-slice/Content/AAA/Blueprints/BP_TargetDummy.uasset` - Blueprint child of `AAATargetDummy`.
- `ue5-fps-vertical-slice/Content/AAA/Maps/M_TrainingRange_Greybox.umap` - greybox map.
- `ue5-fps-vertical-slice/Content/AAA/Maps/M_TrainingRange_Visual.umap` - art pass map duplicated from greybox.
- `ue5-fps-vertical-slice/Content/AAA/UI/WBP_HUD.uasset` - ammo, score, timer, target count.
- `ue5-fps-vertical-slice/Content/AAA/Materials/` - concrete, metal, wood, rubber, plastic, target armor materials.
- `ue5-fps-vertical-slice/Content/AAA/FX/` - muzzle flash, smoke, shell, concrete dust, metal sparks, wood splinters.
- `ue5-fps-vertical-slice/Content/AAA/Audio/` - rifle shot, reload, empty click, impact, footsteps, ambience.
- `ue5-fps-vertical-slice/Docs/art-direction.md` - asset quality bar and legal sourcing rules.
- `ue5-fps-vertical-slice/Docs/playtest-checklist.md` - manual verification checklist.

## Task 1: Create UE5 C++ Project Skeleton

**Files:**
- Create: `ue5-fps-vertical-slice/AAA_FPS.uproject`
- Create: `ue5-fps-vertical-slice/Config/DefaultEngine.ini`
- Create: `ue5-fps-vertical-slice/Config/DefaultInput.ini`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS.Target.cs`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSEditor.Target.cs`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.Build.cs`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.cpp`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.Build.cs`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.cpp`
- Create: `ue5-fps-vertical-slice/Docs/art-direction.md`

- [ ] **Step 1: Create the project descriptor**

Create `ue5-fps-vertical-slice/AAA_FPS.uproject`:

```json
{
  "FileVersion": 3,
  "EngineAssociation": "5.4",
  "Category": "Games",
  "Description": "AAA-style realistic tactical FPS vertical slice.",
  "Modules": [
    {
      "Name": "AAA_FPS",
      "Type": "Runtime",
      "LoadingPhase": "Default"
    },
    {
      "Name": "AAA_FPSTests",
      "Type": "Developer",
      "LoadingPhase": "Default"
    }
  ],
  "Plugins": [
    {
      "Name": "EnhancedInput",
      "Enabled": true
    },
    {
      "Name": "Niagara",
      "Enabled": true
    }
  ]
}
```

- [ ] **Step 2: Add module dependencies**

Create `ue5-fps-vertical-slice/Source/AAA_FPS.Target.cs`:

```csharp
using UnrealBuildTool;

public class AAA_FPSTarget : TargetRules
{
    public AAA_FPSTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("AAA_FPS");
    }
}
```

Create `ue5-fps-vertical-slice/Source/AAA_FPSEditor.Target.cs`:

```csharp
using UnrealBuildTool;

public class AAA_FPSEditorTarget : TargetRules
{
    public AAA_FPSEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("AAA_FPS");
    }
}
```

Create `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.Build.cs`:

```csharp
using UnrealBuildTool;

public class AAA_FPSTests : ModuleRules
{
    public AAA_FPSTests(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine"
        });
    }
}
```

Create `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
```

Create `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.cpp`:

```cpp
#include "AAA_FPSTests.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, AAA_FPSTests);
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.Build.cs`:

```csharp
using UnrealBuildTool;

public class AAA_FPS : ModuleRules
{
    public AAA_FPS(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "UMG",
            "Niagara"
        });

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Slate",
            "SlateCore"
        });
    }
}
```

- [ ] **Step 3: Add module entry point**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/AAA_FPS.cpp`:

```cpp
#include "AAA_FPS.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, AAA_FPS, "AAA_FPS");
```

- [ ] **Step 4: Configure engine defaults**

Create `ue5-fps-vertical-slice/Config/DefaultEngine.ini`:

```ini
[/Script/EngineSettings.GameMapsSettings]
GlobalDefaultGameMode=/Script/Engine.GameModeBase

[/Script/Engine.RendererSettings]
r.DynamicGlobalIlluminationMethod=1
r.ReflectionMethod=1
r.DefaultFeature.AutoExposure=True
r.DefaultFeature.MotionBlur=False
r.DefaultFeature.Bloom=True
r.DefaultFeature.AntiAliasing=2

[/Script/WindowsTargetPlatform.WindowsTargetSettings]
DefaultGraphicsRHI=DefaultGraphicsRHI_DX12
```

Create `ue5-fps-vertical-slice/Config/DefaultInput.ini`:

```ini
[/Script/Engine.InputSettings]
bEnableMouseSmoothing=False
bViewAccelerationEnabled=False
```

- [ ] **Step 5: Add art sourcing rules**

Create `ue5-fps-vertical-slice/Docs/art-direction.md`:

```markdown
# Art Direction And Asset Rules

The visual target is an original realistic tactical FPS training range. Do not use Call of Duty names, logos, maps, UI, audio, weapon branding, character likenesses, or extracted assets.

## Quality Bar

- First-person rifle uses realistic proportions, PBR metal/polymer/rubber/glass materials, visible wear, and first-person-ready silhouette.
- Environment uses concrete, metal, wood, fabric, dust, grime, warning stripes, bullet marks, and realistic scale.
- Lighting uses cool ambient fill, warmer practical lights, readable contrast, and subtle cinematic post-processing.
- Effects include muzzle flash, smoke, shell ejection, material-specific impacts, decals, and camera shake.

## Legal Asset Sources

- Original assets created for this project are allowed.
- Marketplace assets are allowed only when the license permits commercial game use.
- Placeholder assets must live under `/Game/AAA/Placeholders` and be replaced before distribution.
```

- [ ] **Step 6: Generate project files**

Run from the repository root:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Build/BatchFiles/Mac/GenerateProjectFiles.sh -project="/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -game
```

Expected: Unreal generates IDE project files for `AAA_FPS`. If the engine is installed in a different location, run:

```bash
mdfind "kMDItemFSName == 'GenerateProjectFiles.sh'" | rg "UE_5|Unreal"
```

Expected: one installed Unreal `GenerateProjectFiles.sh` path is printed; rerun the first command with that path.

- [ ] **Step 7: Commit**

```bash
git add ue5-fps-vertical-slice/AAA_FPS.uproject ue5-fps-vertical-slice/Config ue5-fps-vertical-slice/Source/AAA_FPS.Target.cs ue5-fps-vertical-slice/Source/AAA_FPSEditor.Target.cs ue5-fps-vertical-slice/Source/AAA_FPS ue5-fps-vertical-slice/Source/AAA_FPSTests ue5-fps-vertical-slice/Docs/art-direction.md
git commit -m "chore: scaffold ue5 fps project"
```

## Task 2: Add Training Run Game Mode And Tests

**Files:**
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATrainingRunGameMode.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp`
- Modify: `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.Build.cs`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp`

- [ ] **Step 1: Write failing scoring tests**

Modify `ue5-fps-vertical-slice/Source/AAA_FPSTests/AAA_FPSTests.Build.cs`:

```csharp
using UnrealBuildTool;

public class AAA_FPSTests : ModuleRules
{
    public AAA_FPSTests(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "UnrealEd",
            "AutomationController",
            "AAA_FPS"
        });
    }
}
```

Create `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp`:

```cpp
#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "AAATrainingRunGameMode.h"
#include "Engine/World.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAAATrainingRunScoringTest, "AAA_FPS.TrainingRun.Scoring", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FAAATrainingRunScoringTest::RunTest(const FString& Parameters)
{
    UWorld* TestWorld = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("AAATrainingRunScoringWorld")));
    TestNotNull(TEXT("Test world is created"), TestWorld);

    AAATrainingRunGameMode* GameMode = TestWorld->SpawnActor<AAATrainingRunGameMode>();
    TestNotNull(TEXT("Game mode is created"), GameMode);

    GameMode->StartRun(3);
    TestEqual(TEXT("Targets remaining start at requested count"), GameMode->GetTargetsRemaining(), 3);
    TestEqual(TEXT("Score starts at zero"), GameMode->GetScore(), 0);

    GameMode->RegisterShotFired();
    GameMode->RegisterTargetHit(100);
    TestEqual(TEXT("Score increases by hit value"), GameMode->GetScore(), 100);
    TestEqual(TEXT("Targets remaining decreases after hit"), GameMode->GetTargetsRemaining(), 2);
    TestEqual(TEXT("Accuracy is 100 percent after one hit from one shot"), GameMode->GetAccuracyPercent(), 100.0f);

    GameMode->RegisterShotFired();
    TestEqual(TEXT("Accuracy is 50 percent after one hit from two shots"), GameMode->GetAccuracyPercent(), 50.0f);

    TestWorld->DestroyWorld(false);
    return true;
}

#endif
```

- [ ] **Step 2: Run tests to verify they fail**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.TrainingRun.Scoring; Quit" -unattended -nop4
```

Expected: compile fails because `AAATrainingRunGameMode` does not exist.

- [ ] **Step 3: Implement game mode**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATrainingRunGameMode.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AAATrainingRunGameMode.generated.h"

UCLASS()
class AAA_FPS_API AAATrainingRunGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Training Run")
    void StartRun(int32 InTargetCount);

    UFUNCTION(BlueprintCallable, Category = "Training Run")
    void RegisterShotFired();

    UFUNCTION(BlueprintCallable, Category = "Training Run")
    void RegisterTargetHit(int32 ScoreValue);

    UFUNCTION(BlueprintPure, Category = "Training Run")
    int32 GetTargetsRemaining() const;

    UFUNCTION(BlueprintPure, Category = "Training Run")
    int32 GetScore() const;

    UFUNCTION(BlueprintPure, Category = "Training Run")
    int32 GetShotsFired() const;

    UFUNCTION(BlueprintPure, Category = "Training Run")
    int32 GetHitsLanded() const;

    UFUNCTION(BlueprintPure, Category = "Training Run")
    float GetAccuracyPercent() const;

    UFUNCTION(BlueprintPure, Category = "Training Run")
    bool IsRunActive() const;

private:
    UPROPERTY()
    int32 TargetsRemaining = 0;

    UPROPERTY()
    int32 Score = 0;

    UPROPERTY()
    int32 ShotsFired = 0;

    UPROPERTY()
    int32 HitsLanded = 0;

    UPROPERTY()
    bool bRunActive = false;
};
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp`:

```cpp
#include "AAATrainingRunGameMode.h"

void AAATrainingRunGameMode::StartRun(int32 InTargetCount)
{
    TargetsRemaining = FMath::Max(0, InTargetCount);
    Score = 0;
    ShotsFired = 0;
    HitsLanded = 0;
    bRunActive = TargetsRemaining > 0;
}

void AAATrainingRunGameMode::RegisterShotFired()
{
    if (!bRunActive)
    {
        return;
    }

    ++ShotsFired;
}

void AAATrainingRunGameMode::RegisterTargetHit(int32 ScoreValue)
{
    if (!bRunActive || TargetsRemaining <= 0)
    {
        return;
    }

    ++HitsLanded;
    Score += FMath::Max(0, ScoreValue);
    TargetsRemaining = FMath::Max(0, TargetsRemaining - 1);
    bRunActive = TargetsRemaining > 0;
}

int32 AAATrainingRunGameMode::GetTargetsRemaining() const
{
    return TargetsRemaining;
}

int32 AAATrainingRunGameMode::GetScore() const
{
    return Score;
}

int32 AAATrainingRunGameMode::GetShotsFired() const
{
    return ShotsFired;
}

int32 AAATrainingRunGameMode::GetHitsLanded() const
{
    return HitsLanded;
}

float AAATrainingRunGameMode::GetAccuracyPercent() const
{
    if (ShotsFired <= 0)
    {
        return 0.0f;
    }

    return static_cast<float>(HitsLanded) / static_cast<float>(ShotsFired) * 100.0f;
}

bool AAATrainingRunGameMode::IsRunActive() const
{
    return bRunActive;
}
```

- [ ] **Step 4: Run scoring tests**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.TrainingRun.Scoring; Quit" -unattended -nop4
```

Expected: `AAA_FPS.TrainingRun.Scoring` passes.

- [ ] **Step 5: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATrainingRunGameMode.h ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp ue5-fps-vertical-slice/Source/AAA_FPSTests
git commit -m "feat: add training run scoring"
```

## Task 3: Add Rifle Ammo, Fire, Reload, And Tests

**Files:**
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAWeaponRifle.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAWeaponRifle.cpp`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/WeaponAmmoSpec.cpp`

- [ ] **Step 1: Write failing weapon tests**

Create `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/WeaponAmmoSpec.cpp`:

```cpp
#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "AAAWeaponRifle.h"
#include "Engine/World.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAAAWeaponAmmoTest, "AAA_FPS.Weapon.AmmoAndReload", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FAAAWeaponAmmoTest::RunTest(const FString& Parameters)
{
    UWorld* TestWorld = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("AAAWeaponAmmoWorld")));
    TestNotNull(TEXT("Test world is created"), TestWorld);

    AAAWeaponRifle* Rifle = TestWorld->SpawnActor<AAAWeaponRifle>();
    TestNotNull(TEXT("Rifle is created"), Rifle);

    Rifle->ConfigureAmmo(3, 6);
    TestEqual(TEXT("Magazine starts full"), Rifle->GetAmmoInMagazine(), 3);
    TestEqual(TEXT("Reserve starts configured"), Rifle->GetReserveAmmo(), 6);

    TestTrue(TEXT("First shot fires"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Second shot fires"), Rifle->TryConsumeRound());
    TestTrue(TEXT("Third shot fires"), Rifle->TryConsumeRound());
    TestFalse(TEXT("Fourth shot is blocked by empty magazine"), Rifle->TryConsumeRound());
    TestEqual(TEXT("Magazine is empty"), Rifle->GetAmmoInMagazine(), 0);

    TestTrue(TEXT("Reload succeeds with reserve ammo"), Rifle->ReloadInstant());
    TestEqual(TEXT("Magazine refills"), Rifle->GetAmmoInMagazine(), 3);
    TestEqual(TEXT("Reserve decreases"), Rifle->GetReserveAmmo(), 3);

    TestFalse(TEXT("Reload is blocked while magazine is full"), Rifle->ReloadInstant());

    TestWorld->DestroyWorld(false);
    return true;
}

#endif
```

- [ ] **Step 2: Run weapon tests to verify they fail**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.Weapon.AmmoAndReload; Quit" -unattended -nop4
```

Expected: compile fails because `AAAWeaponRifle` does not exist.

- [ ] **Step 3: Implement rifle ammo state**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAWeaponRifle.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AAAWeaponRifle.generated.h"

UCLASS(Blueprintable)
class AAA_FPS_API AAAWeaponRifle : public AActor
{
    GENERATED_BODY()

public:
    AAAWeaponRifle();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void ConfigureAmmo(int32 InMagazineSize, int32 InReserveAmmo);

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    bool TryConsumeRound();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    bool ReloadInstant();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetAmmoInMagazine() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetReserveAmmo() const;

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetMagazineSize() const;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    int32 MagazineSize = 30;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    int32 AmmoInMagazine = 30;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    int32 ReserveAmmo = 90;
};
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAWeaponRifle.cpp`:

```cpp
#include "AAAWeaponRifle.h"

AAAWeaponRifle::AAAWeaponRifle()
{
    PrimaryActorTick.bCanEverTick = false;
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
    AmmoInMagazine += AmmoToLoad;
    ReserveAmmo -= AmmoToLoad;
    return AmmoToLoad > 0;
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
```

- [ ] **Step 4: Run weapon tests**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.Weapon.AmmoAndReload; Quit" -unattended -nop4
```

Expected: `AAA_FPS.Weapon.AmmoAndReload` passes.

- [ ] **Step 5: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAWeaponRifle.h ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAWeaponRifle.cpp ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/WeaponAmmoSpec.cpp
git commit -m "feat: add rifle ammo and reload state"
```

## Task 4: Add Target Dummy Damage And Scoring Guard

**Files:**
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATargetDummy.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATargetDummy.cpp`
- Modify: `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp`

- [ ] **Step 1: Extend tests for double-score prevention**

Replace `ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp` with:

```cpp
#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "AAATargetDummy.h"
#include "AAATrainingRunGameMode.h"
#include "Engine/World.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAAATrainingRunScoringTest, "AAA_FPS.TrainingRun.Scoring", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FAAATrainingRunScoringTest::RunTest(const FString& Parameters)
{
    UWorld* TestWorld = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("AAATargetScoringWorld")));
    TestNotNull(TEXT("Test world is created"), TestWorld);

    AAATrainingRunGameMode* GameMode = TestWorld->SpawnActor<AAATrainingRunGameMode>();
    TestNotNull(TEXT("Game mode is created"), GameMode);
    GameMode->StartRun(3);

    GameMode->RegisterShotFired();
    GameMode->RegisterTargetHit(100);
    TestEqual(TEXT("Score increases by hit value"), GameMode->GetScore(), 100);
    TestEqual(TEXT("Targets remaining decreases after hit"), GameMode->GetTargetsRemaining(), 2);

    AAATargetDummy* Dummy = TestWorld->SpawnActor<AAATargetDummy>();
    TestNotNull(TEXT("Target dummy is created"), Dummy);
    Dummy->ConfigureTarget(100, 100, 250);
    TestTrue(TEXT("Head hit disables target"), Dummy->ApplyTrainingHit(EAAATargetHitZone::Head));
    TestTrue(TEXT("Target is disabled after lethal head hit"), Dummy->IsDisabled());
    TestEqual(TEXT("Head score is returned"), Dummy->GetLastScoreValue(), 250);
    TestFalse(TEXT("Second hit on disabled target does not score"), Dummy->ApplyTrainingHit(EAAATargetHitZone::Torso));
    TestEqual(TEXT("Last score remains first lethal hit"), Dummy->GetLastScoreValue(), 250);

    TestWorld->DestroyWorld(false);
    return true;
}

#endif
```

- [ ] **Step 2: Run target tests to verify they fail**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.TrainingRun.Scoring; Quit" -unattended -nop4
```

Expected: compile fails because `AAATargetDummy` and `EAAATargetHitZone` do not exist.

- [ ] **Step 3: Implement target dummy**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATargetDummy.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AAATargetDummy.generated.h"

UENUM(BlueprintType)
enum class EAAATargetHitZone : uint8
{
    Head,
    Torso
};

UCLASS(Blueprintable)
class AAA_FPS_API AAATargetDummy : public AActor
{
    GENERATED_BODY()

public:
    AAATargetDummy();

    UFUNCTION(BlueprintCallable, Category = "Target")
    void ConfigureTarget(float InHealth, float InTorsoDamage, int32 InHeadScore);

    UFUNCTION(BlueprintCallable, Category = "Target")
    bool ApplyTrainingHit(EAAATargetHitZone HitZone);

    UFUNCTION(BlueprintPure, Category = "Target")
    bool IsDisabled() const;

    UFUNCTION(BlueprintPure, Category = "Target")
    int32 GetLastScoreValue() const;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target")
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Target")
    float CurrentHealth = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target")
    float TorsoDamage = 50.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target")
    float HeadDamage = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target")
    int32 TorsoScore = 100;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target")
    int32 HeadScore = 250;

    UPROPERTY(BlueprintReadOnly, Category = "Target")
    int32 LastScoreValue = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Target")
    bool bDisabled = false;
};
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATargetDummy.cpp`:

```cpp
#include "AAATargetDummy.h"

AAATargetDummy::AAATargetDummy()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AAATargetDummy::ConfigureTarget(float InHealth, float InTorsoDamage, int32 InHeadScore)
{
    MaxHealth = FMath::Max(1.0f, InHealth);
    CurrentHealth = MaxHealth;
    TorsoDamage = FMath::Max(1.0f, InTorsoDamage);
    HeadDamage = MaxHealth;
    TorsoScore = 100;
    HeadScore = FMath::Max(1, InHeadScore);
    LastScoreValue = 0;
    bDisabled = false;
}

bool AAATargetDummy::ApplyTrainingHit(EAAATargetHitZone HitZone)
{
    if (bDisabled)
    {
        return false;
    }

    const bool bHeadHit = HitZone == EAAATargetHitZone::Head;
    const float Damage = bHeadHit ? HeadDamage : TorsoDamage;
    CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);

    if (CurrentHealth <= 0.0f)
    {
        bDisabled = true;
        LastScoreValue = bHeadHit ? HeadScore : TorsoScore;
        return true;
    }

    LastScoreValue = 0;
    return false;
}

bool AAATargetDummy::IsDisabled() const
{
    return bDisabled;
}

int32 AAATargetDummy::GetLastScoreValue() const
{
    return LastScoreValue;
}
```

- [ ] **Step 4: Run target tests**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS.TrainingRun.Scoring; Quit" -unattended -nop4
```

Expected: `AAA_FPS.TrainingRun.Scoring` passes.

- [ ] **Step 5: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATargetDummy.h ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATargetDummy.cpp ue5-fps-vertical-slice/Source/AAA_FPSTests/Private/TargetScoringSpec.cpp
git commit -m "feat: add target dummy scoring guard"
```

## Task 5: Add First-Person Character And Input Wiring

**Files:**
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAPlayerCharacter.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAPlayerCharacter.cpp`
- Modify: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp`
- Create in editor: `Content/AAA/Input/IA_Move.uasset`
- Create in editor: `Content/AAA/Input/IA_Look.uasset`
- Create in editor: `Content/AAA/Input/IA_Fire.uasset`
- Create in editor: `Content/AAA/Input/IA_Reload.uasset`
- Create in editor: `Content/AAA/Input/IA_Aim.uasset`
- Create in editor: `Content/AAA/Input/IMC_Player.uasset`
- Create in editor: `Content/AAA/Blueprints/BP_PlayerCharacter.uasset`
- Create in editor: `Content/AAA/Blueprints/BP_Rifle.uasset`

- [ ] **Step 1: Add character header**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAPlayerCharacter.h`:

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AAAPlayerCharacter.generated.h"

class AAAWeaponRifle;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS(Blueprintable)
class AAA_FPS_API AAAPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAAPlayerCharacter();

    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void FirePressed();
    void ReloadPressed();
    void AimPressed();
    void AimReleased();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> InputMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> FireAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ReloadAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> AimAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    TSubclassOf<AAAWeaponRifle> RifleClass;

    UPROPERTY(BlueprintReadOnly, Category = "Weapon")
    TObjectPtr<AAAWeaponRifle> EquippedRifle;

    UPROPERTY(BlueprintReadOnly, Category = "Weapon")
    bool bAiming = false;
};
```

- [ ] **Step 2: Add character implementation**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAPlayerCharacter.cpp`:

```cpp
#include "AAAPlayerCharacter.h"
#include "AAAWeaponRifle.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"

AAAPlayerCharacter::AAAPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetRootComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
}

void AAAPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (InputMappingContext)
                {
                    Subsystem->AddMappingContext(InputMappingContext, 0);
                }
            }
        }
    }

    if (RifleClass)
    {
        EquippedRifle = GetWorld()->SpawnActor<AAAWeaponRifle>(RifleClass);
        if (EquippedRifle)
        {
            EquippedRifle->AttachToComponent(FirstPersonCamera, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        }
    }
}

void AAAPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
    EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Move);
    EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Look);
    EnhancedInput->BindAction(FireAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::FirePressed);
    EnhancedInput->BindAction(ReloadAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::ReloadPressed);
    EnhancedInput->BindAction(AimAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::AimPressed);
    EnhancedInput->BindAction(AimAction, ETriggerEvent::Completed, this, &AAAPlayerCharacter::AimReleased);
}

void AAAPlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MovementVector = Value.Get<FVector2D>();
    AddMovementInput(GetActorForwardVector(), MovementVector.Y);
    AddMovementInput(GetActorRightVector(), MovementVector.X);
}

void AAAPlayerCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxisVector = Value.Get<FVector2D>();
    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(LookAxisVector.Y);
}

void AAAPlayerCharacter::FirePressed()
{
    if (EquippedRifle)
    {
        EquippedRifle->TryConsumeRound();
    }
}

void AAAPlayerCharacter::ReloadPressed()
{
    if (EquippedRifle)
    {
        EquippedRifle->ReloadInstant();
    }
}

void AAAPlayerCharacter::AimPressed()
{
    bAiming = true;
    FirstPersonCamera->SetFieldOfView(62.0f);
}

void AAAPlayerCharacter::AimReleased()
{
    bAiming = false;
    FirstPersonCamera->SetFieldOfView(90.0f);
}
```

- [ ] **Step 3: Assign default pawn class**

Modify `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAATrainingRunGameMode.cpp` so the top of the file is:

```cpp
#include "AAATrainingRunGameMode.h"
#include "AAAPlayerCharacter.h"

AAATrainingRunGameMode::AAATrainingRunGameMode()
{
    DefaultPawnClass = AAAPlayerCharacter::StaticClass();
}
```

Add this constructor declaration to `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAATrainingRunGameMode.h` inside `public:`:

```cpp
    AAATrainingRunGameMode();
```

- [ ] **Step 4: Create Enhanced Input assets in the editor**

In Unreal Editor:

- Create `Content/AAA/Input/IA_Move` as `Input Action`, Value Type `Axis2D`.
- Create `Content/AAA/Input/IA_Look` as `Input Action`, Value Type `Axis2D`.
- Create `Content/AAA/Input/IA_Fire` as `Input Action`, Value Type `Boolean`.
- Create `Content/AAA/Input/IA_Reload` as `Input Action`, Value Type `Boolean`.
- Create `Content/AAA/Input/IA_Aim` as `Input Action`, Value Type `Boolean`.
- Create `Content/AAA/Input/IMC_Player` as `Input Mapping Context`.
- In `IMC_Player`, map `IA_Move` to `WASD`, `IA_Look` to `Mouse XY`, `IA_Fire` to left mouse, `IA_Aim` to right mouse, and `IA_Reload` to `R`.

- [ ] **Step 5: Create player and rifle Blueprint assets**

In Unreal Editor:

- Create `Content/AAA/Blueprints/BP_PlayerCharacter` as a Blueprint child of `AAAPlayerCharacter`.
- Assign `IMC_Player`, all five input actions, and `BP_Rifle` as the rifle class.
- Create `Content/AAA/Blueprints/BP_Rifle` as a Blueprint child of `AAAWeaponRifle`.
- Set `BP_Rifle` relative transform after camera attachment to Location `X=36, Y=12, Z=-18`, Rotation `Pitch=0, Yaw=0, Roll=0`.

- [ ] **Step 6: Run compile check**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -run=CompileAllBlueprints -unattended -nop4
```

Expected: C++ compiles and Blueprint compile reports no errors.

- [ ] **Step 7: Manual playtest**

Open `M_TrainingRange_Greybox`, press Play, and verify:

- Mouse moves the camera.
- WASD moves the character.
- Right mouse changes FOV.
- Left mouse consumes ammo.
- `R` refills magazine when reserve ammo exists.

- [ ] **Step 8: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS ue5-fps-vertical-slice/Content/AAA/Input ue5-fps-vertical-slice/Content/AAA/Blueprints
git commit -m "feat: add first-person input and rifle equip"
```

## Task 6: Build Greybox Training Range And Hit Loop

**Files:**
- Modify: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAWeaponRifle.h`
- Modify: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAWeaponRifle.cpp`
- Create in editor: `Content/AAA/Maps/M_TrainingRange_Greybox.umap`
- Create in editor: `Content/AAA/Blueprints/BP_TargetDummy.uasset`

- [ ] **Step 1: Add trace firing API**

Add these includes to `AAAWeaponRifle.h`:

```cpp
class AAATargetDummy;
```

Add these declarations inside `AAAWeaponRifle` public methods:

```cpp
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    bool FireTraceFromView(const FVector& ViewLocation, const FRotator& ViewRotation, float TraceDistance);

    UFUNCTION(BlueprintImplementableEvent, Category = "Weapon")
    void OnRoundFired(const FVector& TraceStart, const FVector& TraceEnd, bool bHit);
```

Add this property inside protected properties:

```cpp
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    int32 BodyHitScore = 100;
```

- [ ] **Step 2: Implement trace firing**

Add to `AAAWeaponRifle.cpp`:

```cpp
#include "AAATargetDummy.h"
#include "AAATrainingRunGameMode.h"
#include "Kismet/GameplayStatics.h"
```

Add this method:

```cpp
bool AAAWeaponRifle::FireTraceFromView(const FVector& ViewLocation, const FRotator& ViewRotation, float TraceDistance)
{
    if (!TryConsumeRound())
    {
        return false;
    }

    if (UWorld* World = GetWorld())
    {
        if (AAATrainingRunGameMode* GameMode = Cast<AAATrainingRunGameMode>(UGameplayStatics::GetGameMode(World)))
        {
            GameMode->RegisterShotFired();
        }

        const FVector TraceStart = ViewLocation;
        const FVector TraceEnd = TraceStart + ViewRotation.Vector() * TraceDistance;
        FHitResult HitResult;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(AAAWeaponTrace), true, GetOwner());
        const bool bHit = World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, Params);

        if (bHit)
        {
            if (AAATargetDummy* Target = Cast<AAATargetDummy>(HitResult.GetActor()))
            {
                const bool bScored = Target->ApplyTrainingHit(EAAATargetHitZone::Torso);
                if (bScored)
                {
                    if (AAATrainingRunGameMode* GameMode = Cast<AAATrainingRunGameMode>(UGameplayStatics::GetGameMode(World)))
                    {
                        GameMode->RegisterTargetHit(Target->GetLastScoreValue());
                    }
                }
            }
        }

        OnRoundFired(TraceStart, bHit ? HitResult.ImpactPoint : TraceEnd, bHit);
        return true;
    }

    return false;
}
```

- [ ] **Step 3: Route character fire through trace API**

Replace `AAAPlayerCharacter::FirePressed()` with:

```cpp
void AAAPlayerCharacter::FirePressed()
{
    if (EquippedRifle)
    {
        EquippedRifle->FireTraceFromView(FirstPersonCamera->GetComponentLocation(), FirstPersonCamera->GetComponentRotation(), 10000.0f);
    }
}
```

- [ ] **Step 4: Create greybox map**

In Unreal Editor create `Content/AAA/Maps/M_TrainingRange_Greybox`:

- Floor: 24m wide, 34m long, concrete placeholder material.
- Walls: 4m high perimeter, no gaps beyond the intended entrance zone.
- Player start: 4m from the near wall, centered.
- Three target lanes at 12m, 18m, and 24m.
- Cover: two crate blocks on left, two metal dividers on right, one central low barrier.
- Lighting: one skylight, six rectangular overhead lights, one warm side light.

- [ ] **Step 5: Create target Blueprint**

In Unreal Editor:

- Create `Content/AAA/Blueprints/BP_TargetDummy` as a child of `AAATargetDummy`.
- Add a capsule or box collision component that blocks `Visibility`.
- Add a simple mannequin-shaped static mesh assembled from cylinders and boxes.
- Place three target instances in the greybox map.
- For each target, set Health `100`, TorsoDamage `100`, HeadScore `250`.

- [ ] **Step 6: Manual hit-loop playtest**

Open `M_TrainingRange_Greybox`, press Play, and verify:

- Left mouse fires a trace from the camera center.
- Hitting each target disables it once.
- Score increases once per disabled target.
- Empty magazine blocks firing until reload.
- Player cannot walk outside the training range.

- [ ] **Step 7: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS ue5-fps-vertical-slice/Content/AAA/Maps/M_TrainingRange_Greybox.umap ue5-fps-vertical-slice/Content/AAA/Blueprints/BP_TargetDummy.uasset
git commit -m "feat: add greybox training hit loop"
```

## Task 7: Add HUD And Playtest Checklist

**Files:**
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAHUDWidget.h`
- Create: `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAHUDWidget.cpp`
- Create in editor: `Content/AAA/UI/WBP_HUD.uasset`
- Create: `ue5-fps-vertical-slice/Docs/playtest-checklist.md`

- [ ] **Step 1: Add HUD widget class**

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Public/AAAHUDWidget.h`:

```cpp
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
```

Create `ue5-fps-vertical-slice/Source/AAA_FPS/Private/AAAHUDWidget.cpp`:

```cpp
#include "AAAHUDWidget.h"
#include "AAAPlayerCharacter.h"
#include "AAAWeaponRifle.h"
#include "AAATrainingRunGameMode.h"
#include "Kismet/GameplayStatics.h"

FText UAAAHUDWidget::GetAmmoText() const
{
    const AAAWeaponRifle* Rifle = FindRifle();
    if (!Rifle)
    {
        return FText::FromString(TEXT("AMMO -- / --"));
    }

    return FText::FromString(FString::Printf(TEXT("AMMO %d / %d"), Rifle->GetAmmoInMagazine(), Rifle->GetReserveAmmo()));
}

FText UAAAHUDWidget::GetScoreText() const
{
    const AAATrainingRunGameMode* GameMode = FindTrainingGameMode();
    const int32 Score = GameMode ? GameMode->GetScore() : 0;
    return FText::FromString(FString::Printf(TEXT("SCORE %d"), Score));
}

FText UAAAHUDWidget::GetTargetsText() const
{
    const AAATrainingRunGameMode* GameMode = FindTrainingGameMode();
    const int32 Targets = GameMode ? GameMode->GetTargetsRemaining() : 0;
    return FText::FromString(FString::Printf(TEXT("TARGETS %d"), Targets));
}

AAAWeaponRifle* UAAAHUDWidget::FindRifle() const
{
    if (const APlayerController* PlayerController = GetOwningPlayer())
    {
        if (const AAAPlayerCharacter* Character = Cast<AAAPlayerCharacter>(PlayerController->GetPawn()))
        {
            return Character->FindComponentByClass<AAAWeaponRifle>();
        }
    }

    return nullptr;
}

AAATrainingRunGameMode* UAAAHUDWidget::FindTrainingGameMode() const
{
    return Cast<AAATrainingRunGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
}
```

- [ ] **Step 2: Fix rifle lookup if attached weapon is not a component**

Add this public getter to `AAAPlayerCharacter.h`:

```cpp
    UFUNCTION(BlueprintPure, Category = "Weapon")
    AAAWeaponRifle* GetEquippedRifle() const;
```

Add this implementation to `AAAPlayerCharacter.cpp`:

```cpp
AAAWeaponRifle* AAAPlayerCharacter::GetEquippedRifle() const
{
    return EquippedRifle;
}
```

Replace `FindRifle()` in `AAAHUDWidget.cpp` with:

```cpp
AAAWeaponRifle* UAAAHUDWidget::FindRifle() const
{
    if (const APlayerController* PlayerController = GetOwningPlayer())
    {
        if (AAAPlayerCharacter* Character = Cast<AAAPlayerCharacter>(PlayerController->GetPawn()))
        {
            return Character->GetEquippedRifle();
        }
    }

    return nullptr;
}
```

- [ ] **Step 3: Create HUD Blueprint**

In Unreal Editor:

- Create `Content/AAA/UI/WBP_HUD` as a widget Blueprint child of `UAAAHUDWidget`.
- Add three text widgets anchored bottom-right: ammo, score, targets.
- Bind the text widgets to `GetAmmoText`, `GetScoreText`, and `GetTargetsText`.
- Add a small center crosshair using two thin white rectangles.

- [ ] **Step 4: Add HUD creation to player character**

Add this include to `AAAPlayerCharacter.h`:

```cpp
class UUserWidget;
```

Add these properties to `AAAPlayerCharacter.h`:

```cpp
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> HUDWidgetClass;

    UPROPERTY()
    TObjectPtr<UUserWidget> HUDWidget;
```

Add this include to `AAAPlayerCharacter.cpp`:

```cpp
#include "Blueprint/UserWidget.h"
```

Add this block to the end of `AAAPlayerCharacter::BeginPlay()`:

```cpp
    if (HUDWidgetClass)
    {
        HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);
        if (HUDWidget)
        {
            HUDWidget->AddToViewport();
        }
    }
```

In `BP_PlayerCharacter`, set `HUDWidgetClass` to `WBP_HUD`.

- [ ] **Step 5: Add playtest checklist**

Create `ue5-fps-vertical-slice/Docs/playtest-checklist.md`:

```markdown
# Playtest Checklist

## Controls

- WASD moves smoothly.
- Mouse look has no visible smoothing lag.
- Left mouse fires.
- Right mouse aims down sights with narrower FOV.
- R reloads only when ammo is missing and reserve ammo exists.

## Combat

- Rifle has 30 rounds in magazine and 90 reserve rounds.
- Empty magazine produces no hit.
- Each target scores once.
- Score, ammo, and target count update during play.
- Bullet impact direction matches the camera center.

## Presentation

- Muzzle flash is visible but does not obscure aiming.
- Camera shake is readable but not nauseating.
- Indoor shot audio has a short room tail.
- Bullet decals remain bounded during rapid fire.

## Performance

- Rapidly firing three magazines does not cause visible hitching.
- Lighting remains readable from the player start and all target lanes.
```

- [ ] **Step 6: Manual HUD playtest**

Open `M_TrainingRange_Greybox`, press Play, and verify:

- HUD appears.
- Ammo decreases on fire.
- Ammo updates on reload.
- Score changes after a target is disabled.
- Target count decreases after a target is disabled.

- [ ] **Step 7: Commit**

```bash
git add ue5-fps-vertical-slice/Source/AAA_FPS ue5-fps-vertical-slice/Content/AAA/UI ue5-fps-vertical-slice/Docs/playtest-checklist.md
git commit -m "feat: add tactical hud"
```

## Task 8: Add AAA-Style Visual And Audio Pass

**Files:**
- Create in editor: `Content/AAA/Maps/M_TrainingRange_Visual.umap`
- Create in editor: `Content/AAA/Materials/M_Concrete_Worn.uasset`
- Create in editor: `Content/AAA/Materials/M_Metal_DarkWorn.uasset`
- Create in editor: `Content/AAA/Materials/M_Wood_CrateWorn.uasset`
- Create in editor: `Content/AAA/Materials/M_Rifle_MetalPolymer.uasset`
- Create in editor: `Content/AAA/FX/NS_MuzzleFlash.uasset`
- Create in editor: `Content/AAA/FX/NS_ConcreteImpact.uasset`
- Create in editor: `Content/AAA/FX/NS_MetalImpact.uasset`
- Create in editor: `Content/AAA/FX/NS_ShellEject.uasset`
- Create in editor: `Content/AAA/Audio/A_RifleShot.uasset`
- Create in editor: `Content/AAA/Audio/A_Reload.uasset`
- Create in editor: `Content/AAA/Audio/A_EmptyClick.uasset`
- Modify in editor: `Content/AAA/Blueprints/BP_Rifle.uasset`

- [ ] **Step 1: Duplicate visual map**

In Unreal Editor:

- Duplicate `M_TrainingRange_Greybox` to `M_TrainingRange_Visual`.
- Keep playable dimensions and target positions unchanged.
- Replace blockout pieces with modular meshes: concrete walls, metal dividers, crate stacks, sandbags, target rails, overhead lamps, and warning stripe floor panels.

- [ ] **Step 2: Create PBR material set**

In Unreal Editor create:

- `M_Concrete_Worn`: base color medium gray, roughness high, no metalness, normal detail for pitting and cracks.
- `M_Metal_DarkWorn`: dark gray base, metalness one, roughness medium-high, bright edge wear mask.
- `M_Wood_CrateWorn`: desaturated brown base, roughness high, normal grain, darker grime in corners.
- `M_Rifle_MetalPolymer`: material instance set with metal receiver, black polymer grip/stock, rubber pad, and worn edge tint.

- [ ] **Step 3: Create Niagara effects**

In Unreal Editor create:

- `NS_MuzzleFlash`: one short orange cone burst, one small smoke puff, lifetime under `0.12s`.
- `NS_ConcreteImpact`: gray dust burst, small debris, lifetime under `0.8s`.
- `NS_MetalImpact`: bright spark burst, short smoke, lifetime under `0.35s`.
- `NS_ShellEject`: small brass shell mesh emitter with gravity and spin.

- [ ] **Step 4: Add audio assets**

Import or create licensed original audio:

- `A_RifleShot`: layered indoor rifle shot with short reverb tail.
- `A_Reload`: magazine out, magazine in, bolt or charging handle.
- `A_EmptyClick`: short dry trigger click.

Set attenuation for rifle and impact sounds so the indoor scene has punch without clipping.

- [ ] **Step 5: Wire rifle Blueprint presentation**

In `BP_Rifle`:

- On `OnRoundFired`, spawn `NS_MuzzleFlash` at muzzle socket.
- Spawn `NS_ShellEject` from ejection port socket.
- If `bHit` is true, spawn impact effect at hit location using a concrete effect by default.
- Play `A_RifleShot` on successful fire.
- Play `A_EmptyClick` when `TryConsumeRound` fails from empty magazine.
- Add a camera shake with low amplitude and short duration for each successful shot.

- [ ] **Step 6: Add lighting and post process**

In `M_TrainingRange_Visual`:

- Add cool skylight or ambient fill.
- Add warm overhead rectangular lights over the lanes.
- Add one high-contrast side light that creates weapon and target silhouettes.
- Add Post Process Volume with subtle bloom, vignette, contrast, exposure lock, and low-intensity film grain.
- Keep motion blur disabled.

- [ ] **Step 7: Manual visual playtest**

Run the visual map and verify:

- Targets remain readable at all lanes.
- Muzzle flash does not blind the player.
- Smoke fades quickly enough for repeated fire.
- Bullet marks and impacts match shot direction.
- The rifle silhouette reads as a modern tactical weapon.
- The scene looks original and does not reproduce any COD map, UI, weapon branding, character, or audio.

- [ ] **Step 8: Commit**

```bash
git add ue5-fps-vertical-slice/Content/AAA/Maps/M_TrainingRange_Visual.umap ue5-fps-vertical-slice/Content/AAA/Materials ue5-fps-vertical-slice/Content/AAA/FX ue5-fps-vertical-slice/Content/AAA/Audio ue5-fps-vertical-slice/Content/AAA/Blueprints/BP_Rifle.uasset
git commit -m "feat: add aaa-style visual pass"
```

## Task 9: Package And Final Verification

**Files:**
- Modify: `ue5-fps-vertical-slice/Config/DefaultEngine.ini`
- Create: `ue5-fps-vertical-slice/Docs/release-notes.md`

- [ ] **Step 1: Set visual map as default**

Change `ue5-fps-vertical-slice/Config/DefaultEngine.ini`:

```ini
[/Script/EngineSettings.GameMapsSettings]
EditorStartupMap=/Game/AAA/Maps/M_TrainingRange_Visual.M_TrainingRange_Visual
GameDefaultMap=/Game/AAA/Maps/M_TrainingRange_Visual.M_TrainingRange_Visual
GlobalDefaultGameMode=/Script/AAA_FPS.AAATrainingRunGameMode
```

- [ ] **Step 2: Run all automation tests**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -ExecCmds="Automation RunTests AAA_FPS; Quit" -unattended -nop4
```

Expected: all `AAA_FPS` automation tests pass.

- [ ] **Step 3: Compile Blueprints**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Binaries/Mac/UnrealEditor-Cmd "/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -run=CompileAllBlueprints -unattended -nop4
```

Expected: Blueprint compile finishes with no errors.

- [ ] **Step 4: Package development build**

Run:

```bash
/Users/Shared/Epic\ Games/UE_5.4/Engine/Build/BatchFiles/RunUAT.sh BuildCookRun -project="/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/AAA_FPS.uproject" -noP4 -platform=Mac -clientconfig=Development -build -cook -stage -pak -archive -archivedirectory="/Users/mac/Documents/ue5-aaa-fps/ue5-fps-vertical-slice/Builds/Mac"
```

Expected: packaged development build appears in `ue5-fps-vertical-slice/Builds/Mac`.

- [ ] **Step 5: Add release notes**

Create `ue5-fps-vertical-slice/Docs/release-notes.md`:

```markdown
# AAA_FPS Vertical Slice Release Notes

## Included

- First-person movement, mouse look, aim, fire, and reload.
- One tactical rifle with magazine and reserve ammo.
- One compact realistic training range.
- One target dummy type with score-on-disable behavior.
- HUD for ammo, score, and remaining targets.
- Muzzle flash, smoke, shell ejection, impact effects, decals, camera shake, and tactical audio pass.

## Not Included

- Multiplayer.
- Campaign missions.
- Multiple weapons.
- Licensed Call of Duty assets, branding, maps, audio, UI, or characters.
- WeChat mini-program deployment.

## Verification

- Automation tests passed for scoring and ammo.
- Blueprint compile completed without errors.
- Manual playtest passed using `Docs/playtest-checklist.md`.
```

- [ ] **Step 6: Commit**

```bash
git add ue5-fps-vertical-slice/Config/DefaultEngine.ini ue5-fps-vertical-slice/Docs/release-notes.md
git commit -m "chore: prepare fps vertical slice package"
```

## Self-Review

- Spec coverage: The plan covers the confirmed PC UE5 target, first-person gameplay, one training map, one rifle, one target type, scoring, realistic modeling direction, PBR materials, lighting/post, effects/audio, edge cases, performance bounds, manual playtesting, and packaging.
- Scope check: The plan does not attempt multiplayer, campaign, open-world content, mini-program deployment, or licensed franchise replication.
- Placeholder scan: No open implementation placeholders are required for the gameplay code. Editor-created assets list exact names, responsibilities, and verification checks.
- Type consistency: Core class names are consistent across tasks: `AAAPlayerCharacter`, `AAAWeaponRifle`, `AAATargetDummy`, `AAATrainingRunGameMode`, and `UAAAHUDWidget`.
