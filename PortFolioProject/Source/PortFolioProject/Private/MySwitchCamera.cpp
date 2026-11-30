// Fill out your copyright notice in the Description page of Project Settings.


#include "MySwitchCamera.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"

// Sets default values
AMySwitchCamera::AMySwitchCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));

	SetRootComponent(Camera);

}

// Called when the game starts or when spawned
void AMySwitchCamera::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AMySwitchCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsMoving)
	{
		FVector NewLocation = FMath::VInterpTo(
			GetActorLocation(),
			TargetCameraLocation,
			DeltaTime,
			CameraMoveSpeed
		);
		FRotator NewRotation = FMath::RInterpTo(
			GetActorRotation(),
			TargetCameraRotation,
			DeltaTime,
			CameraMoveSpeed
		);

		SetActorLocation(NewLocation);
		SetActorRotation(NewRotation);

		if (
			FVector::DistSquared(NewLocation, TargetCameraLocation) < 4.0f &&
			NewRotation.Equals(TargetCameraRotation, 0.5f))
		{
			SetActorLocation(TargetCameraLocation);
			SetActorRotation(TargetCameraRotation);

			bIsMoving = false;
			CurrentHoldTime = 0.0f;

		}
	}

	if (!bIsMoving && PlayerController != nullptr &&
		OriginalViewTarget != nullptr)
	{
		CurrentHoldTime += DeltaTime;

		if (CurrentHoldTime >= CameraHoldTime)
		{
			ReturnToPlayerCamera();
		}
	}
}
void AMySwitchCamera::StartCameraSequence(
	AActor* TargetActor,
	APlayerController* InPlayerController)

{
	if (!IsValid(TargetActor) || !IsValid(InPlayerController))
	{
		return;
	}

	PlayerController = InPlayerController;

	OriginalViewTarget = PlayerController->GetViewTarget();

	FVector PlayerCameraLocation;
	FRotator PlayerCameraRotation;

	PlayerController->GetPlayerViewPoint(
		PlayerCameraLocation,
		PlayerCameraRotation
	);

	SetActorLocation(PlayerCameraLocation);
	SetActorRotation(PlayerCameraRotation);

	FVector TargetLocation = TargetActor->GetActorLocation();

	FVector CameraOffset = FVector(300.0f, -400.0f, 200.0f);

	TargetCameraLocation = TargetLocation + CameraOffset;

	TargetCameraRotation =
		(TargetLocation - TargetCameraLocation).Rotation();

	PlayerController->SetViewTargetWithBlend(this, 0.5f);

	bIsMoving = true;

	CurrentHoldTime = 0.8f;
}

void AMySwitchCamera::ReturnToPlayerCamera()
{
	if (IsValid(PlayerController) && IsValid(OriginalViewTarget))
	{
		PlayerController->SetViewTargetWithBlend(
			OriginalViewTarget,
			0.5f
		);
	}
	bIsMoving = false;
	CurrentHoldTime = 0.0f;

	OriginalViewTarget = nullptr;
	PlayerController = nullptr;
}

