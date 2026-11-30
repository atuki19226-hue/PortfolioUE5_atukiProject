
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MySwitchCamera.generated.h"

class UCameraComponent;
class APlayerController;

UCLASS()
class PORTFOLIOPROJECT_API AMySwitchCamera : public AActor
{
	GENERATED_BODY()

public:

	AMySwitchCamera();

protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* Camera;

	AActor* OriginalViewTarget = nullptr;

	APlayerController* PlayerController = nullptr;

	FVector TargetCameraLocation;

	FRotator TargetCameraRotation;

	bool bIsMoving = false;

	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraMoveSpeed = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraHoldTime = 2.0f;

	float CurrentHoldTime = 0.0f;

public:

	virtual void Tick(float DeltaTime) override;

	void StartCameraSequence(
		AActor* TargetActor,
		APlayerController* InPlayerController
	);

	void ReturnToPlayerCamera();
};
