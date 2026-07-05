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

    UFUNCTION(BlueprintCallable, Category = "Target|Scoring")
    void ConfigureTarget(float InHealth, float InTorsoDamage, int32 InHeadScore);

    UFUNCTION(BlueprintCallable, Category = "Target|Scoring")
    bool ApplyTrainingHit(EAAATargetHitZone HitZone);

    UFUNCTION(BlueprintPure, Category = "Target|Scoring")
    bool IsDisabled() const;

    UFUNCTION(BlueprintPure, Category = "Target|Scoring")
    int32 GetLastScoreValue() const;

private:
    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    float CurrentHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    float TorsoDamage = 100.0f;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    float HeadDamage = 100.0f;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    int32 TorsoScore = 100;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    int32 HeadScore = 250;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    int32 LastScoreValue = 0;

    UPROPERTY(VisibleAnywhere, Category = "Target|Scoring")
    bool bDisabled = false;
};
