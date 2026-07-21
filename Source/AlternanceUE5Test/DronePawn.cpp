#include "DronePawn.h"

#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/CollisionProfile.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"

ADronePawn::ADronePawn()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	SetRootComponent(Mesh);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Mesh);
	SpringArm->TargetArmLength = 400.f;
	SpringArm->bUsePawnControlRotation = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
}

void ADronePawn::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Remove from the previous local player, then bind to the new one.
	SetMappingContextActive(false);
	InputPlayerController = Cast<APlayerController>(GetController());
	SetMappingContextActive(true);
}

void ADronePawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	SetMappingContextActive(false);
	Super::EndPlay(EndPlayReason);
}

void ADronePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	ApplyMovement(DeltaTime);
}

void ADronePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		UE_LOG(LogTemp, Warning, TEXT("ADronePawn requires EnhancedInputComponent. Check Project Settings -> Input."));
		return;
	}

	if (!MappingContext || !MoveForwardAction || !MoveRightAction || !MoveUpAction || !RotateYawAction)
	{
		UE_LOG(LogTemp, Warning, TEXT("ADronePawn: assign MappingContext and all Input Actions on the Blueprint CDO."));
	}

	BindAction(EnhancedInput, MoveForwardAction, &ADronePawn::OnMoveForward);
	BindAction(EnhancedInput, MoveRightAction, &ADronePawn::OnMoveRight);
	BindAction(EnhancedInput, MoveUpAction, &ADronePawn::OnMoveUp);
	BindAction(EnhancedInput, RotateYawAction, &ADronePawn::OnRotateYaw);
}

void ADronePawn::BindAction(
	UEnhancedInputComponent* Input,
	const UInputAction* Action,
	void (ADronePawn::*Handler)(const FInputActionValue&))
{
	if (!Input || !Action)
	{
		return;
	}

	Input->BindAction(Action, ETriggerEvent::Triggered, this, Handler);
	Input->BindAction(Action, ETriggerEvent::Completed, this, Handler);
}

void ADronePawn::OnMoveForward(const FInputActionValue& Value)
{
	MovementInput.Y = Value.Get<float>();
}

void ADronePawn::OnMoveRight(const FInputActionValue& Value)
{
	MovementInput.X = Value.Get<float>();
}

void ADronePawn::OnMoveUp(const FInputActionValue& Value)
{
	MovementInput.Z = Value.Get<float>();
}

void ADronePawn::OnRotateYaw(const FInputActionValue& Value)
{
	YawInput = Value.Get<float>();
}

void ADronePawn::ApplyMovement(float DeltaTime)
{
	if (MovementInput.IsNearlyZero() && FMath::IsNearlyZero(YawInput))
	{
		return;
	}

	if (!MovementInput.IsNearlyZero())
	{
		const FVector WorldDirection =
			(GetActorForwardVector() * MovementInput.Y) +
			(GetActorRightVector() * MovementInput.X) +
			(FVector::UpVector * MovementInput.Z);

		AddActorWorldOffset(WorldDirection.GetSafeNormal() * MoveSpeed * DeltaTime, true);
	}

	if (!FMath::IsNearlyZero(YawInput))
	{
		AddActorWorldRotation(FRotator(0.f, YawInput * YawSpeed * DeltaTime, 0.f));
	}
}

UEnhancedInputLocalPlayerSubsystem* ADronePawn::GetInputSubsystem(const APlayerController* PlayerController) const
{
	if (!PlayerController)
	{
		return nullptr;
	}

	const ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
	return LocalPlayer
		? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer)
		: nullptr;
}

void ADronePawn::SetMappingContextActive(bool bActive)
{
	if (!MappingContext)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem = GetInputSubsystem(InputPlayerController.Get());
	if (!Subsystem)
	{
		return;
	}

	if (bActive)
	{
		Subsystem->AddMappingContext(MappingContext, MappingPriority);
	}
	else
	{
		Subsystem->RemoveMappingContext(MappingContext);
	}
}
