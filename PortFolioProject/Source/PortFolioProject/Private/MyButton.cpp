
#include "MyButton.h"
#include "ButtonInteractableInterface.h"
#include "MySwitchCamera.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "MyButtonManager.h"

AMyButton::AMyButton()
{
	PrimaryActorTick.bCanEverTick = false;

	ButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonMesh"));
	SetRootComponent(ButtonMesh);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);

	TriggerBox->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));

	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionObjectType(ECC_WorldDynamic);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerBox->SetGenerateOverlapEvents(true);

	ButtonMesh->SetGenerateOverlapEvents(false);
}

void AMyButton::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(
		this,
		&AMyButton::OnOverlapBegin
	);
}


void AMyButton::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor == nullptr || OtherActor == this || bIsActivated)
	{
		return;
	}

	bIsActivated = true;

	if (IsValid(ButtonManager))
	{
		ButtonManager->CheckSwitches();
	}

	UE_LOG(LogTemp, Warning, TEXT("Button Activated:%s"), *GetName());

	OnButtonPressed.Broadcast();

	APlayerController* PlayerController =
		UGameplayStatics::GetPlayerController(this, 0);

	for (AActor* TargetActor : TargetActors)
	{
		if (!IsValid(TargetActor))
		{
			continue;
		}

		if (TargetActor->GetClass()->ImplementsInterface(
			UButtonInteractableInterface::StaticClass()))
		{
			IButtonInteractableInterface::Execute_OnButtonActivated(TargetActor);

			UE_LOG(LogTemp, Warning,
				TEXT("Target Actor Activated: %s"),
				*TargetActor->GetName());

			if (IsValid(SwitchCamera) &&
				PlayerController != nullptr &&
				!bHasPlayedCameraSequence)
			{
				SwitchCamera->StartCameraSequence(
					TargetActor,
					PlayerController
				);

				bHasPlayedCameraSequence = true;
			}
		}
	}
}


void AMyButton::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AMyButton::IsActivated() const
{
	return bIsActivated;
}

