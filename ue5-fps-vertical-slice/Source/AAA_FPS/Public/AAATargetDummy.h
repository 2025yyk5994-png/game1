#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AAATargetTypes.h"
#include "AAATargetDummy.generated.h"

UCLASS(Blueprintable)
class AAA_FPS_API AAATargetDummy : public AActor
{
    GENERATED_BODY()

public:
    AAATargetDummy();

    UFUNCTION(BlueprintCallable, Category = "Target|Scoring")
    void ConfigureTarget(float InHealth, float InTorsoDamage, int32 InHeadScore);

    UFUNCTION(BlueprintCallable, Category = "Target|Scoring")
    void ResetTarget();

    UFUNCTION(BlueprintCallable, Category = "Target|Scoring")
    bool ApplyTrainingHit(EAAATargetHitZone HitZone);

    UFUNCTION(BlueprintPure, Category = "Target|Scoring")
    bool IsDisabled() const;

    UFUNCTION(BlueprintPure, Category = "Target|Scoring")
    int32 GetLastScoreValue() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target|Scoring")
    float MaxHealth = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target|Scoring")
    float TorsoDamage = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target|Scoring")
    int32 TorsoScore = 100;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Target|Scoring")
    int32 HeadScore = 250;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Target|Scoring")
    float CurrentHealth = 100.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Target|Scoring")
    int32 LastScoreValue = 0;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Target|Scoring")
    bool bDisabled = false;
};
