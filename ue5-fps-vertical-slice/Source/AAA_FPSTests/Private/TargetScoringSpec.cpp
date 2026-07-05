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

    World->DestroyWorld(false);

    return true;
}
