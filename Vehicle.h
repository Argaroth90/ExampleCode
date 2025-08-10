// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Vehicle.generated.h"

/**
 * 
 */
UCLASS()
class TANKWARFARE_API AVehicle : public ABasePawn
{
	GENERATED_BODY()

public:
	AVehicle();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void Tick(float DeltaTime) override;

	void HandleDestruction();

	APlayerController* GetVehiclePlayerController() const { return VehiclePlayerController; }

protected:

	virtual void BeginPlay() override;

private:

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UCameraComponent* PlayerCamera;

	void Move(float Value);

	void Turn(float Value);

	UPROPERTY(EditAnywhere, Category = "Movement")
	float Speed = 200;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float TurnRate = 100;

	APlayerController* VehiclePlayerController;
	
};
