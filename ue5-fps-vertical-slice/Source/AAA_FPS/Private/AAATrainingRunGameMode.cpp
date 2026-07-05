#include "AAATrainingRunGameMode.h"

#include "AAAPlayerCharacter.h"
#include "AAATargetDummy.h"
#include "EngineUtils.h"

AAATrainingRunGameMode::AAATrainingRunGameMode()
{
    DefaultPawnClass = AAAPlayerCharacter::StaticClass();
}

void AAATrainingRunGameMode::BeginPlay()
{
    Super::BeginPlay();

    int32 TargetCount = 0;
    if (UWorld* World = GetWorld())
    {
        for (TActorIterator<AAATargetDummy> TargetIterator(World); TargetIterator; ++TargetIterator)
        {
            ++TargetCount;
        }
    }

    StartRun(TargetCount);
}

void AAATrainingRunGameMode::StartRun(int32 InTargetCount)
{
    TargetsRemaining = FMath::Max(0, InTargetCount);
    Score = 0;
    ShotsFired = 0;
    HitsLanded = 0;
    ProcessedTargetHits = 0;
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

    if (ProcessedTargetHits >= ShotsFired)
    {
        return;
    }

    ++ProcessedTargetHits;
    Score += FMath::Max(0, ScoreValue);
    ++HitsLanded;
    --TargetsRemaining;

    if (TargetsRemaining == 0)
    {
        bRunActive = false;
    }
}

bool AAATrainingRunGameMode::RegisterTargetHitOnTarget(AAATargetDummy* Target, EAAATargetHitZone HitZone)
{
    if (!bRunActive || TargetsRemaining <= 0 || !Target)
    {
        return false;
    }

    if (ProcessedTargetHits >= ShotsFired)
    {
        return false;
    }

    ++ProcessedTargetHits;

    if (!Target->ApplyTrainingHit(HitZone))
    {
        return false;
    }

    Score += FMath::Max(0, Target->GetLastScoreValue());
    ++HitsLanded;
    --TargetsRemaining;

    if (TargetsRemaining == 0)
    {
        bRunActive = false;
    }

    return true;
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
    if (ShotsFired == 0)
    {
        return 0.0f;
    }

    return static_cast<float>(HitsLanded) / static_cast<float>(ShotsFired) * 100.0f;
}

bool AAATrainingRunGameMode::IsRunActive() const
{
    return bRunActive;
}
