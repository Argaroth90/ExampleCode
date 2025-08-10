// Fill out your copyright notice in the Description page of Project Settings.


#include "Vehicle.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

AVehicle::AVehicle()
{
	// Create default subobject for Spring Arm
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);

	// Crfeate default subobject for Player Camera and attaching it to Spring Arm
	PlayerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PlayerCamera"));
	PlayerCamera->SetupAttachment(SpringArm);
}

void AVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Setting up input binding
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AVehicle::Move);

	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AVehicle::Turn);

	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AVehicle::Fire);

}

void AVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (VehiclePlayerController)
	{
		FHitResult HitResult;
		// Getting Mouse cursor position on objects
		VehiclePlayerController->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, HitResult);

		// Drawing Debug Sphere at hit location
		// DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 100.f, 12, FColor::Red, false, -1);

		RotateTurret(HitResult.ImpactPoint);
	}
}

void AVehicle::HandleDestruction()
{
	Super::HandleDestruction();

	// Hidding Player vehicle and disabling tick
	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
}

void AVehicle::BeginPlay()
{
	Super::BeginPlay();

	// Casting to get APlayer controollers from Controllers
	VehiclePlayerController = Cast<APlayerController>(GetController());
}

void AVehicle::Move(float Value)
{

	FVector DeltaLocation(0.f);
	DeltaLocation.X = Value * UGameplayStatics::GetWorldDeltaSeconds(this) * Speed;

	AddActorLocalOffset(DeltaLocation, true);
}

void AVehicle::Turn(float Value)
{
	FRotator DeltaRotation = FRotator::ZeroRotator;
	DeltaRotation.Yaw = Value * UGameplayStatics::GetWorldDeltaSeconds(this) * TurnRate;

	AddActorLocalRotation(DeltaRotation, true);
}
