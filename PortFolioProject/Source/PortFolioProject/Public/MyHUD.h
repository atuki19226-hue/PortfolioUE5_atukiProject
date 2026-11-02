#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MyHUD.generated.h"

UCLASS()
class PORTFOLIOPROJECT_API AMyHUD
    : public AHUD
{
    GENERATED_BODY()

protected:
    UPROPERTY(EditDefaultsOnly,
        Category = "UI")
    TSubclassOf<class UUserWidget>
        ReticleWidgetClass;

    UPROPERTY()
    class UUserWidget* ReticleWidget;

    virtual void BeginPlay() override;
};