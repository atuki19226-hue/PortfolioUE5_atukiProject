
#include "MyDoor.h"

AMyDoor::AMyDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));

	SetRootComponent(DoorMesh);
}

void AMyDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedLocation = DoorMesh->GetRelativeLocation();

	OpenLocation = ClosedLocation + OpenOffset;
}

void AMyDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsOpen)
	{
		return;
	}

	FVector CurrentLocation = DoorMesh->GetRelativeLocation();

	FVector NewLocation = FMath::VInterpTo(
		CurrentLocation,
		OpenLocation,
		DeltaTime,
		OpenSpeed
	);

	DoorMesh->SetRelativeLocation(NewLocation);

	if (FVector::DistSquared(NewLocation, OpenLocation) < 1.0f)
	{
		DoorMesh->SetRelativeLocation(OpenLocation);
		bIsOpen = false;
	}
}

void AMyDoor::OpenDoor()
{
	bIsOpen = true;
}

void AMyDoor::OnButtonActivated_Implementation()
{
	OpenDoor();
}
