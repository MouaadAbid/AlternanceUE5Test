#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "DronePawn.generated.h"

class APlayerController;
class UCameraComponent;
class UEnhancedInputComponent;
class UEnhancedInputLocalPlayerSubsystem;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
class UStaticMeshComponent;

/**
 * Arcade drone pawn.
 * Hierarchy: Mesh (root) -> SpringArm -> Camera
 *
 * Enhanced Input writes intent; Tick applies it with DeltaTime.
 */
UCLASS()
class ALTERNANCEUE5TEST_API ADronePawn : public APawn
{
	GENERATED_BODY()

public:
	ADronePawn();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void NotifyControllerChanged() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UStaticMeshComponent* GetMesh() const { return Mesh; }
	USpringArmComponent* GetSpringArm() const { return SpringArm; }
	UCameraComponent* GetCamera() const { return Camera; }

protected:
	/** Assign in BP / Class Defaults. Do not hard-load paths at runtime. */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveForwardAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveRightAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveUpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> RotateYawAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (ClampMin = "0"))
	int32 MappingPriority = 0;

	/** Centimeters per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0.0"))
	float MoveSpeed = 800.f;

	/** Degrees per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0.0"))
	float YawSpeed = 120.f;

	void OnMoveForward(const FInputActionValue& Value);
	void OnMoveRight(const FInputActionValue& Value);
	void OnMoveUp(const FInputActionValue& Value);
	void OnRotateYaw(const FInputActionValue& Value);

private:
	void ApplyMovement(float DeltaTime);
	void BindAction(UEnhancedInputComponent* Input, const UInputAction* Action, void (ADronePawn::*Handler)(const FInputActionValue&));
	void SetMappingContextActive(bool bActive);

	UEnhancedInputLocalPlayerSubsystem* GetInputSubsystem(const APlayerController* PlayerController) const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> Camera;

	/** Local-space move intent: X = right, Y = forward, Z = up. */
	FVector MovementInput = FVector::ZeroVector;

	/** Yaw intent in [-1, 1]. */
	float YawInput = 0.f;

	/** Controller that currently owns our mapping context (needed for clean removal). */
	TWeakObjectPtr<APlayerController> InputPlayerController;
};
