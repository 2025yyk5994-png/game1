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

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintPure, Category = "Player|Weapon")
    AAAWeaponRifle* GetEquippedRifle() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player|Camera")
    UCameraComponent* FirstPersonCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputMappingContext* PlayerInputMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputAction* MoveAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputAction* LookAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputAction* FireAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputAction* ReloadAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    UInputAction* AimAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Weapon")
    TSubclassOf<AAAWeaponRifle> RifleClass;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Player|Weapon")
    AAAWeaponRifle* EquippedRifle;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Player|Weapon")
    bool bAiming;

private:
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void FirePressed();
    void ReloadPressed();
    void AimPressed();
    void AimReleased();
};
