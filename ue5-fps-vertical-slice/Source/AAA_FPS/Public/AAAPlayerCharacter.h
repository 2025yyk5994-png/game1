#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AAAPlayerCharacter.generated.h"

class AAAWeaponRifle;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UUserWidget;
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
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player|Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputMappingContext> PlayerInputMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputAction> FireAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputAction> ReloadAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Input")
    TObjectPtr<UInputAction> AimAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|Weapon")
    TSubclassOf<AAAWeaponRifle> RifleClass;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Player|Weapon")
    TObjectPtr<AAAWeaponRifle> EquippedRifle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Player|HUD")
    TSubclassOf<UUserWidget> HUDWidgetClass;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Player|HUD")
    TObjectPtr<UUserWidget> HUDWidget;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Player|Weapon")
    bool bAiming;

private:
    void AddInputMappingContext();
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void FirePressed();
    void ReloadPressed();
    void AimPressed();
    void AimReleased();
};
