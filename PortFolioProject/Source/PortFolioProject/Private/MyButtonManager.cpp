
#include "MyButtonManager.h"

#include "MyButton.h"
#include "ButtonInteractableInterface.h"

AMyButtonManager::AMyButtonManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AMyButtonManager::BeginPlay()
{
    Super::BeginPlay();
}

void AMyButtonManager::CheckSwitches()
{
    if (bHasTriggered)
    {
        return;
    }

    if (RequiredButtons.Num() == 0)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("No buttons registered!"));

        return;
    }

    for (AMyButton* Button : RequiredButtons)
    {
        if (!IsValid(Button) || !Button->IsActivated())
        {
            return;
        }
    }

    bHasTriggered = true;

    UE_LOG(LogTemp, Warning,
        TEXT("All buttons activated!"));

    for (AActor* TargetActor : TargetActors)
    {
        if (!IsValid(TargetActor))
        {
            continue;
        }

        if (TargetActor->GetClass()->ImplementsInterface(
            UButtonInteractableInterface::StaticClass()))
        {
            IButtonInteractableInterface::Execute_OnButtonActivated(
                TargetActor
            );

            UE_LOG(LogTemp, Warning,
                TEXT("Gimmick Activated: %s"),
                *TargetActor->GetName());
        }
    }
}
