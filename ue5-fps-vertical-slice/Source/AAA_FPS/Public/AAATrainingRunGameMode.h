#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AAATrainingRunGameMode.generated.h"

UCLASS()
class AAA_FPS_API AAATrainingRunGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    void StartRun(int32 InTargetCount);
    void RegisterShotFired();
    void RegisterTargetHit(int32 ScoreValue);

    int32 GetTargetsRemaining() const;
    int32 GetScore() const;
    int32 GetShotsFired() const;
    int32 GetHitsLanded() const;
    float GetAccuracyPercent() const;
    bool IsRunActive() const;

private:
    int32 TargetsRemaining = 0;
    int32 Score = 0;
    int32 ShotsFired = 0;
    int32 HitsLanded = 0;
    bool bRunActive = false;
};
