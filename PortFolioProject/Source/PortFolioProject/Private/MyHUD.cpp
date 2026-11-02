#include "MyHUD.h"
#include "Blueprint/UserWidget.h"

void AMyHUD::BeginPlay()
{
    Super::BeginPlay();

    if (ReticleWidgetClass)
    {
        ReticleWidget = CreateWidget<UUserWidget>(GetWorld(), ReticleWidgetClass);

        if (ReticleWidget)
        {
            ReticleWidget->AddToViewport();
        }
    }
}