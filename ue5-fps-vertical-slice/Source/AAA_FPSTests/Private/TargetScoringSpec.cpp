#include "AAATargetDummy.h"
#include "AAATrainingRunGameMode.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FTargetScoringSpec,
    "AAA_FPS.TrainingRun.Scoring",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTargetScoringSpec::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    TestNotNull(TEXT("Transient world should be created"), World);
    if (!World)
    {
        return false;
    }

    AAATrainingRunGameMode* GameMode = World->SpawnActor<AAATrainingRunGameMode>();
    TestNotNull(TEXT("Training run game mode should spawn"), GameMode);
    if (!GameMode)
    {
        World->DestroyWorld(false);
        return false;
    }

    GameMode->StartRun(3);

    TestEqual(TEXT("StartRun sets target count"), GameMode->GetTargetsRemaining(), 3);
    TestEqual(TEXT("StartRun resets score"), GameMode->GetScore(), 0);
    TestTrue(TEXT("Positive target count starts an active run"), GameMode->IsRunActive());

    GameMode->RegisterTargetHit(1000);

    TestEqual(TEXT("No-shot hit does not add score"), GameMode->GetScore(), 0);
    TestEqual(TEXT("No-shot hit does not consume target"), GameMode->GetTargetsRemaining(), 3);
    TestEqual(TEXT("No-shot hit does not count as landed"), GameMode->GetHitsLanded(), 0);

    GameMode->RegisterShotFired();
    GameMode->RegisterTargetHit(100);

    TestEqual(TEXT("Hit adds score"), GameMode->GetScore(), 100);
    TestEqual(TEXT("Hit decrements targets"), GameMode->GetTargetsRemaining(), 2);
    TestEqual(TEXT("One shot and one hit is 100 percent accuracy"), GameMode->GetAccuracyPercent(), 100.0f);

    GameMode->RegisterShotFired();

    TestEqual(TEXT("Second shot without hit is 50 percent accuracy"), GameMode->GetAccuracyPercent(), 50.0f);

    GameMode->RegisterTargetHit(-50);

    TestEqual(TEXT("Negative hit score does not reduce accumulated score"), GameMode->GetScore(), 100);
    TestEqual(TEXT("Negative score hit still consumes a remaining target"), GameMode->GetTargetsRemaining(), 1);
    TestEqual(TEXT("Negative score hit counts as landed hit"), GameMode->GetHitsLanded(), 2);

    GameMode->RegisterShotFired();
    GameMode->RegisterTargetHit(25);

    TestEqual(TEXT("Final hit consumes final target"), GameMode->GetTargetsRemaining(), 0);
    TestEqual(TEXT("Final hit adds score"), GameMode->GetScore(), 125);
    TestFalse(TEXT("Run deactivates after all targets are hit"), GameMode->IsRunActive());

    GameMode->RegisterShotFired();
    GameMode->RegisterTargetHit(1000);

    TestEqual(TEXT("Inactive run ignores shots"), GameMode->GetShotsFired(), 3);
    TestEqual(TEXT("Inactive run ignores hits"), GameMode->GetHitsLanded(), 3);
    TestEqual(TEXT("Inactive run score remains unchanged"), GameMode->GetScore(), 125);
    TestEqual(TEXT("Inactive run target count remains unchanged"), GameMode->GetTargetsRemaining(), 0);

    GameMode->StartRun(0);

    TestEqual(TEXT("Zero targets clamps remaining to zero"), GameMode->GetTargetsRemaining(), 0);
    TestFalse(TEXT("Zero targets does not start an active run"), GameMode->IsRunActive());
    TestEqual(TEXT("Zero target run resets score"), GameMode->GetScore(), 0);
    TestEqual(TEXT("Zero target run resets shots"), GameMode->GetShotsFired(), 0);
    TestEqual(TEXT("Zero target run resets hits"), GameMode->GetHitsLanded(), 0);

    GameMode->StartRun(-1);

    TestEqual(TEXT("Negative targets clamp remaining to zero"), GameMode->GetTargetsRemaining(), 0);
    TestFalse(TEXT("Negative targets do not start an active run"), GameMode->IsRunActive());

    AAATargetDummy* HeadshotTarget = World->SpawnActor<AAATargetDummy>();
    TestNotNull(TEXT("Headshot target dummy should spawn"), HeadshotTarget);
    if (!HeadshotTarget)
    {
        World->DestroyWorld(false);
        return false;
    }

    HeadshotTarget->ConfigureTarget(100.0f, 100.0f, 250);

    TestTrue(
        TEXT("Head hit should disable target and award score"),
        HeadshotTarget->ApplyTrainingHit(EAAATargetHitZone::Head));
    TestTrue(TEXT("Head hit disables target"), HeadshotTarget->IsDisabled());
    TestEqual(TEXT("Head hit awards configured score"), HeadshotTarget->GetLastScoreValue(), 250);

    TestFalse(
        TEXT("Disabled target ignores additional hits"),
        HeadshotTarget->ApplyTrainingHit(EAAATargetHitZone::Head));
    TestEqual(TEXT("Disabled target clears rejected hit score"), HeadshotTarget->GetLastScoreValue(), 0);

    AAATargetDummy* TorsoTarget = World->SpawnActor<AAATargetDummy>();
    TestNotNull(TEXT("Torso target dummy should spawn"), TorsoTarget);
    if (!TorsoTarget)
    {
        World->DestroyWorld(false);
        return false;
    }

    TorsoTarget->ConfigureTarget(100.0f, 60.0f, 250);

    TestFalse(
        TEXT("Non-lethal torso hit should not award score"),
        TorsoTarget->ApplyTrainingHit(EAAATargetHitZone::Torso));
    TestFalse(TEXT("Non-lethal torso hit leaves target enabled"), TorsoTarget->IsDisabled());
    TestEqual(TEXT("Non-lethal torso hit clears score"), TorsoTarget->GetLastScoreValue(), 0);

    TestTrue(
        TEXT("Lethal torso hit should award score"),
        TorsoTarget->ApplyTrainingHit(EAAATargetHitZone::Torso));
    TestTrue(TEXT("Lethal torso hit disables target"), TorsoTarget->IsDisabled());
    TestEqual(TEXT("Lethal torso hit awards torso score"), TorsoTarget->GetLastScoreValue(), 100);

    GameMode->StartRun(2);

    AAATargetDummy* Dummy = World->SpawnActor<AAATargetDummy>();
    TestNotNull(TEXT("Linked scoring target dummy should spawn"), Dummy);
    if (!Dummy)
    {
        World->DestroyWorld(false);
        return false;
    }

    Dummy->ConfigureTarget(100.0f, 100.0f, 250);

    GameMode->RegisterShotFired();
    TestTrue(
        TEXT("Target-aware head hit should score"),
        GameMode->RegisterTargetHitOnTarget(Dummy, EAAATargetHitZone::Head));

    const int32 ScoreAfterDisabled = GameMode->GetScore();
    const int32 RemainingAfterDisabled = GameMode->GetTargetsRemaining();

    TestEqual(TEXT("Linked head hit adds dummy score"), ScoreAfterDisabled, 250);
    TestEqual(TEXT("Linked head hit consumes one target"), RemainingAfterDisabled, 1);

    GameMode->RegisterShotFired();
    TestFalse(
        TEXT("Target-aware disabled target rejects duplicate hit"),
        GameMode->RegisterTargetHitOnTarget(Dummy, EAAATargetHitZone::Head));

    TestEqual(TEXT("Rejected duplicate hit clears dummy score"), Dummy->GetLastScoreValue(), 0);
    TestEqual(TEXT("Rejected duplicate hit does not change run score"), GameMode->GetScore(), ScoreAfterDisabled);
    TestEqual(
        TEXT("Rejected duplicate hit does not consume another target"),
        GameMode->GetTargetsRemaining(),
        RemainingAfterDisabled);

    GameMode->StartRun(2);

    AAATargetDummy* TargetAwareTorsoTarget = World->SpawnActor<AAATargetDummy>();
    TestNotNull(TEXT("Target-aware torso dummy should spawn"), TargetAwareTorsoTarget);
    if (!TargetAwareTorsoTarget)
    {
        World->DestroyWorld(false);
        return false;
    }

    TargetAwareTorsoTarget->ConfigureTarget(100, 60, 250);

    GameMode->RegisterShotFired();
    TestFalse(
        TEXT("Target-aware non-lethal torso hit should not score"),
        GameMode->RegisterTargetHitOnTarget(TargetAwareTorsoTarget, EAAATargetHitZone::Torso));
    TestEqual(TEXT("Non-lethal target-aware torso hit leaves score unchanged"), GameMode->GetScore(), 0);
    TestEqual(TEXT("Non-lethal target-aware torso hit leaves target count unchanged"), GameMode->GetTargetsRemaining(), 2);
    TestEqual(TEXT("Non-lethal target-aware torso hit clears dummy score"), TargetAwareTorsoTarget->GetLastScoreValue(), 0);
    TestFalse(TEXT("Non-lethal target-aware torso hit leaves dummy enabled"), TargetAwareTorsoTarget->IsDisabled());

    TestFalse(
        TEXT("Target-aware torso hit without a new shot is rejected"),
        GameMode->RegisterTargetHitOnTarget(TargetAwareTorsoTarget, EAAATargetHitZone::Torso));
    TestEqual(TEXT("Rejected no-shot torso hit leaves score unchanged"), GameMode->GetScore(), 0);
    TestEqual(TEXT("Rejected no-shot torso hit leaves target count unchanged"), GameMode->GetTargetsRemaining(), 2);
    TestEqual(TEXT("Rejected no-shot torso hit leaves dummy score cleared"), TargetAwareTorsoTarget->GetLastScoreValue(), 0);
    TestFalse(TEXT("Rejected no-shot torso hit leaves dummy enabled"), TargetAwareTorsoTarget->IsDisabled());

    GameMode->RegisterShotFired();
    TestTrue(
        TEXT("Target-aware torso hit with a new shot can score"),
        GameMode->RegisterTargetHitOnTarget(TargetAwareTorsoTarget, EAAATargetHitZone::Torso));
    TestEqual(TEXT("Lethal target-aware torso hit awards torso score"), GameMode->GetScore(), 100);
    TestEqual(TEXT("Lethal target-aware torso hit consumes one target"), GameMode->GetTargetsRemaining(), 1);
    TestEqual(TEXT("Lethal target-aware torso hit stores torso score"), TargetAwareTorsoTarget->GetLastScoreValue(), 100);

    World->DestroyWorld(false);

    return true;
}
