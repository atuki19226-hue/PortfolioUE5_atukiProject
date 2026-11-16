
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ButtonInteractableInterface.generated.h"

UINTERFACE(MinimalAPI)
class UButtonInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class PORTFOLIOPROJECT_API IButtonInteractableInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintNativeEvent, Category = "Button")
	void OnButtonActivated();
};
