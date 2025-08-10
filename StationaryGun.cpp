// Fill out your copyright notice in the Description page of Project Settings.


#include "StationaryGun.h"
#include "Vehicle.h"
#include "Kismet/GameplayStatics.h"
#include "RenderTimer.h"

AStationaryGun::AStationaryGun()
{
}

void AStationaryGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if vehicle is in range and rotate turret
	if (InFireRange())
	{
		RotateTurret(Vehicle->GetActorLocation());
	}
}

void AStationaryGun::HandleDestruction()
{
	Super::HandleDestruction();

	Destroy();
}

void AStationaryGun::BeginPlay()
{
	Super::BeginPlay();

	Vehicle = Cast<AVehicle>(UGameplayStatics::GetPlayerPawn(this, 0));

	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &AStationaryGun::CheckFireCondition, FireRate, true);
}

void AStationaryGun::CheckFireCondition()
{
	if (InFireRange())
	{
		Fire();
	}
}

bool AStationaryGun::InFireRange()
{
	if (Vehicle)
	{
		float Distance = FVector::Dist(GetActorLocation(), Vehicle->GetActorLocation());

		if (Distance <= FireRange)
		{
			return true;
		}
	}

	return false;
}
