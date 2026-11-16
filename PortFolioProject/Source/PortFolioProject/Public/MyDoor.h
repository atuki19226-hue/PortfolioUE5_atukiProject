
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "ButtonInteractableInterface.h"
#include "MyDoor.generated.h"

UCLASS()
class PORTFOLIOPROJECT_API AMyDoor
	: public AActor
	, public IButtonInteractableInterface
{
	GENERATED_BODY()

public:

	AMyDoor();

protected:

	virtual void BeginPlay() override;

	FVector ClosedLocation;

	FVector OpenLocation;

	bool bIsOpen = false;

public:

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	UStaticMeshComponent* DoorMesh;

	UPROPERTY(EditAnywhere, Category = "Door")
	FVector OpenOffset = FVector(0.0f, 0.0f, 300.0f);

	UPROPERTY(EditAnywhere, Category = "Door")
	float OpenSpeed = 2.5f;

	UFUNCTION(BlueprintCallable, Category = "Door")
	void OpenDoor();

	virtual void OnButtonActivated_Implementation() override;
};
