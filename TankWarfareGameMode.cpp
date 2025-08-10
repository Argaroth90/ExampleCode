// Fill out your copyright notice in the Description page of Project Settings.


#include "TankWarfareGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Vehicle.h"
#include "StationaryGun.h"
#include "TankWarfarePlayerController.h"

void ATankWarfareGameMode::ActorDied(AActor* DeadActor)
{
	if (DeadActor == Vehicle)
	{
		Vehicle->HandleDestruction();
		if (TankWarfarePlayerController)
		{
			TankWarfarePlayerController->SetPlayerEnabledState(false);
		}
		GameOver(false);
	}
	else if (AStationaryGun* DestroyedTower = Cast<AStationaryGun>(DeadActor))
	{
		DestroyedTower->HandleDestruction();
		TargetTowers--;
		if (TargetTowers <= 0)
		{
			GameOver(true);
		}
	}
}

void ATankWarfareGameMode::BeginPlay()
{
	Super::BeginPlay();

	HandleGameStart();
}


void ATankWarfareGameMode::HandleGameStart()
{
	// Get Number of enemy towers. Game ends onice all towers are destroyed
	TargetTowers = GetTargetTowerCount();

	Vehicle = Cast<AVehicle>(UGameplayStatics::GetPlayerPawn(this, 0));

	TankWarfarePlayerController = Cast<ATankWarfarePlayerController>(UGameplayStatics::GetPlayerController(this, 0));

	StartGame();

	if (TankWarfarePlayerController)
	{
		TankWarfarePlayerController->SetPlayerEnabledState(false);

		FTimerHandle PlayerEnableTimerHandle;

		FTimerDelegate TimerDelegate = FTimerDelegate::CreateUObject(TankWarfarePlayerController, &ATankWarfarePlayerController::SetPlayerEnabledState, true);

		GetWorldTimerManager().SetTimer(PlayerEnableTimerHandle, TimerDelegate, StartDelay, false);

	}

}

int32 ATankWarfareGameMode::GetTargetTowerCount()
{
	TArray<AActor*> Towers;

	UGameplayStatics::GetAllActorsOfClass(this, AStationaryGun::StaticClass(), Towers);

	return Towers.Num();
}
