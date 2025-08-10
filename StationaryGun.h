// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "StationaryGun.generated.h"

/**
 * 
 */
UCLASS()
class TANKWARFARE_API AStationaryGun : public ABasePawn
{
	GENERATED_BODY()

public:
	AStationaryGun();

	virtual void Tick(float DeltaTime) override;

	void HandleDestruction();

protected:
	void BeginPlay() override;

private:
	// Need to create separate class for player and enemy vehicle
	class AVehicle* Vehicle;

	UPROPERTY(EditAnywhere, Category = "Range Limit")
	float FireRange = 1000.f;

	FTimerHandle FireRateTimerHandle;

	// Need to add various fire paterns and expose values to editor. For now let's leave this hardcoded
	float FireRate = 2.f;

	void CheckFireCondition();

	bool InFireRange();
	
};
