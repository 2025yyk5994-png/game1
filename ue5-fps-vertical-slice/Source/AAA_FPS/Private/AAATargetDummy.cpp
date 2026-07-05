#include "AAATargetDummy.h"

AAATargetDummy::AAATargetDummy()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AAATargetDummy::BeginPlay()
{
    Super::BeginPlay();

    ResetTarget();
}

void AAATargetDummy::ConfigureTarget(float InHealth, float InTorsoDamage, int32 InHeadScore)
{
    MaxHealth = FMath::Max(1.0f, InHealth);
    TorsoDamage = FMath::Max(1.0f, InTorsoDamage);
    HeadScore = FMath::Max(1, InHeadScore);
    ResetTarget();
}

void AAATargetDummy::ResetTarget()
{
    CurrentHealth = MaxHealth;
    LastScoreValue = 0;
    bDisabled = false;
}

bool AAATargetDummy::ApplyTrainingHit(EAAATargetHitZone HitZone)
{
    if (bDisabled)
    {
        LastScoreValue = 0;
        return false;
    }

    LastScoreValue = 0;

    if (HitZone == EAAATargetHitZone::Head)
    {
        CurrentHealth = 0.0f;
        bDisabled = true;
        LastScoreValue = HeadScore;
        return true;
    }

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - TorsoDamage);
    if (CurrentHealth <= 0.0f)
    {
        bDisabled = true;
        LastScoreValue = TorsoScore;
        return true;
    }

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
