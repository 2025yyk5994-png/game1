#include "AAAPlayerCharacter.h"

#include "AAAWeaponRifle.h"
#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"

AAAPlayerCharacter::AAAPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetRootComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->SetFieldOfView(90.0f);

    EquippedRifle = nullptr;
    HUDWidget = nullptr;
    bAiming = false;
}

void AAAPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (RifleClass && GetWorld())
    {
        FActorSpawnParameters SpawnParameters;
        SpawnParameters.Owner = this;
        SpawnParameters.Instigator = this;

        EquippedRifle = GetWorld()->SpawnActor<AAAWeaponRifle>(
            RifleClass,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParameters);

        if (EquippedRifle && FirstPersonCamera)
        {
            EquippedRifle->SetOwner(this);

            const bool bAttached = EquippedRifle->AttachToComponent(
                FirstPersonCamera,
                FAttachmentTransformRules::SnapToTargetNotIncludingScale);
            if (!bAttached)
            {
                UE_LOG(
                    LogTemp,
                    Warning,
                    TEXT("AAAPlayerCharacter failed to attach equipped rifle %s to FirstPersonCamera."),
                    *GetNameSafe(EquippedRifle.Get()));
            }
        }
    }

    if (HUDWidgetClass && IsLocallyControlled())
    {
        if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
        {
            HUDWidget = CreateWidget<UUserWidget>(PlayerController, HUDWidgetClass);
            if (HUDWidget)
            {
                HUDWidget->AddToViewport();
            }
        }
    }
}

void AAAPlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (HUDWidget)
    {
        HUDWidget->RemoveFromParent();
    }

    HUDWidget = nullptr;

    if (IsValid(EquippedRifle))
    {
        EquippedRifle->Destroy();
    }

    EquippedRifle = nullptr;

    Super::EndPlay(EndPlayReason);
}

void AAAPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    AddInputMappingContext();

    UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInputComponent)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("AAAPlayerCharacter expected UEnhancedInputComponent but received %s."),
            *GetNameSafe(PlayerInputComponent));
        return;
    }

    if (MoveAction)
    {
        EnhancedInputComponent->BindAction(MoveAction.Get(), ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Move);
    }

    if (LookAction)
    {
        EnhancedInputComponent->BindAction(LookAction.Get(), ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Look);
    }

    if (FireAction)
    {
        EnhancedInputComponent->BindAction(FireAction.Get(), ETriggerEvent::Started, this, &AAAPlayerCharacter::FirePressed);
    }

    if (ReloadAction)
    {
        EnhancedInputComponent->BindAction(ReloadAction.Get(), ETriggerEvent::Started, this, &AAAPlayerCharacter::ReloadPressed);
    }

    if (AimAction)
    {
        EnhancedInputComponent->BindAction(AimAction.Get(), ETriggerEvent::Started, this, &AAAPlayerCharacter::AimPressed);
        EnhancedInputComponent->BindAction(AimAction.Get(), ETriggerEvent::Completed, this, &AAAPlayerCharacter::AimReleased);
        EnhancedInputComponent->BindAction(AimAction.Get(), ETriggerEvent::Canceled, this, &AAAPlayerCharacter::AimReleased);
    }
}

AAAWeaponRifle* AAAPlayerCharacter::GetEquippedRifle() const
{
    return EquippedRifle.Get();
}

void AAAPlayerCharacter::AddInputMappingContext()
{
    if (!PlayerInputMappingContext)
    {
        return;
    }

    const APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!PlayerController)
    {
        return;
    }

    ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
    if (!LocalPlayer)
    {
        return;
    }

    UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
    if (!InputSubsystem)
    {
        return;
    }

    InputSubsystem->AddMappingContext(PlayerInputMappingContext.Get(), 0);
}

void AAAPlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MovementVector = Value.Get<FVector2D>();

    if (!Controller)
    {
        return;
    }

    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(ForwardDirection, MovementVector.Y);
    AddMovementInput(RightDirection, MovementVector.X);
}

void AAAPlayerCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxisVector = Value.Get<FVector2D>();

    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(LookAxisVector.Y);
}

void AAAPlayerCharacter::FirePressed()
{
    if (EquippedRifle && FirstPersonCamera)
    {
        EquippedRifle->FireTraceFromView(
            FirstPersonCamera->GetComponentLocation(),
            FirstPersonCamera->GetComponentRotation(),
            10000.0f);
    }
}

void AAAPlayerCharacter::ReloadPressed()
{
    if (EquippedRifle)
    {
        EquippedRifle->ReloadInstant();
    }
}

void AAAPlayerCharacter::AimPressed()
{
    bAiming = true;

    if (FirstPersonCamera)
    {
        FirstPersonCamera->SetFieldOfView(62.0f);
    }
}

void AAAPlayerCharacter::AimReleased()
{
    bAiming = false;

    if (FirstPersonCamera)
    {
        FirstPersonCamera->SetFieldOfView(90.0f);
    }
}
