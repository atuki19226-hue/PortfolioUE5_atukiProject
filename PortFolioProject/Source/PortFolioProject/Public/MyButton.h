
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MyButton.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnButtonPressed);

class AMyButtonManager;

class AMySwitchCamera;

UCLASS()

class PORTFOLIOPROJECT_API AMyButton : public AActor
{
	GENERATED_BODY()

public:

	AMyButton();

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

public:

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, Category = "Button")
	UStaticMeshComponent* ButtonMesh;

	UPROPERTY(VisibleAnywhere, Category = "Button")
	UBoxComponent* TriggerBox;

	UPROPERTY(BlueprintAssignable, Category = "Button")
	FOnButtonPressed OnButtonPressed;

	UPROPERTY(EditInstanceOnly, Category = "Button")
	TArray<TObjectPtr<AActor>> TargetActors;

	UPROPERTY(EditInstanceOnly, Category = "Button")
	AMySwitchCamera* SwitchCamera;

	UPROPERTY(EditInstanceOnly, Category = "Button")
	AMyButtonManager* ButtonManager;

	bool bHasPlayedCameraSequence = false;

	bool bIsActivated = false;

	bool IsActivated() const;

};
