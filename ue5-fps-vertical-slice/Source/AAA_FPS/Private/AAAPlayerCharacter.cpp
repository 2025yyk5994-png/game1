#include "AAAPlayerCharacter.h"

#include "AAAWeaponRifle.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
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
    bAiming = false;
}

void AAAPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (const APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
                    ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
            {
                if (PlayerInputMappingContext)
                {
                    InputSubsystem->AddMappingContext(PlayerInputMappingContext, 0);
                }
            }
        }
    }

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
            EquippedRifle->AttachToComponent(
                FirstPersonCamera,
                FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        }
    }
}

void AAAPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInputComponent)
    {
        return;
    }

    if (MoveAction)
    {
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Move);
    }

    if (LookAction)
    {
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAAPlayerCharacter::Look);
    }

    if (FireAction)
    {
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::FirePressed);
    }

    if (ReloadAction)
    {
        EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::ReloadPressed);
    }

    if (AimAction)
    {
        EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AAAPlayerCharacter::AimPressed);
        EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AAAPlayerCharacter::AimReleased);
        EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Canceled, this, &AAAPlayerCharacter::AimReleased);
    }
}

AAAWeaponRifle* AAAPlayerCharacter::GetEquippedRifle() const
{
    return EquippedRifle;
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
    if (EquippedRifle)
    {
        EquippedRifle->TryConsumeRound();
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
