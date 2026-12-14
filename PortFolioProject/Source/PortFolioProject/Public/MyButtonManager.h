// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyButtonManager.generated.h"

class AMyButton;

UCLASS()
class PORTFOLIOPROJECT_API AMyButtonManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyButtonManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	UPROPERTY(EditInstanceOnly, Category = "Button Manager")
	TArray<TObjectPtr<AMyButton>> RequiredButtons;

	UPROPERTY(EditInstanceOnly, Category = "Button Manager")
	TArray<TObjectPtr<AActor>> TargetActors;

	bool bHasTriggered = false;

	void CheckSwitches();

};
