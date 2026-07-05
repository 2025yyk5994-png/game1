#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AAATargetTypes.h"
#include "AAATrainingRunGameMode.generated.h"

class AAATargetDummy;

UCLASS()
class AAA_FPS_API AAATrainingRunGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAATrainingRunGameMode();

    void StartRun(int32 InTargetCount);
    void RegisterShotFired();

    // Registers a score contribution that has already been validated by target hit logic.
    void RegisterTargetHit(int32 ScoreValue);

    UFUNCTION(BlueprintCallable, Category = "TrainingRun|Scoring")
    bool RegisterTargetHitOnTarget(AAATargetDummy* Target, EAAATargetHitZone HitZone);

    int32 GetTargetsRemaining() const;
    int32 GetScore() const;
    int32 GetShotsFired() const;
    int32 GetHitsLanded() const;
    float GetAccuracyPercent() const;
    bool IsRunActive() const;

protected:
    virtual void BeginPlay() override;

private:
    int32 TargetsRemaining = 0;
    int32 Score = 0;
    int32 ShotsFired = 0;
    int32 HitsLanded = 0;
    int32 ProcessedTargetHits = 0;
    bool bRunActive = false;
};
