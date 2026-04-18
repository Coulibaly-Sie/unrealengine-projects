#include "MyPlayerController.h"
#include "Blueprint/UserWidget.h"

AMyPlayerController::AMyPlayerController()
{
    bIsPaused = false;
    PauseMenuWidget = nullptr;

    // Activer la souris pour le mouvement camera
    bShowMouseCursor = false;
    DefaultMouseCursor = EMouseCursor::Default;
}

void AMyPlayerController::BeginPlay()
{
    Super::BeginPlay();

    // On cache le curseur au debut
    SetInputMode(FInputModeGameOnly());
}

void AMyPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    InputComponent->BindAction("Pause", IE_Pressed, this, &AMyPlayerController::TogglePauseMenu);
}

void AMyPlayerController::TogglePauseMenu()
{
    bIsPaused = !bIsPaused;

    if (bIsPaused)
    {
        // Afficher le menu pause
        if (PauseMenuClass)
        {
            PauseMenuWidget = CreateWidget<UUserWidget>(this, PauseMenuClass);
            if (PauseMenuWidget)
            {
                PauseMenuWidget->AddToViewport();
            }
        }

        SetPause(true);
        bShowMouseCursor = true;
        SetInputMode(FInputModeUIOnly());
    }
    else
    {
        // Fermer le menu pause
        if (PauseMenuWidget)
        {
            PauseMenuWidget->RemoveFromViewport();
            PauseMenuWidget = nullptr;
        }

        SetPause(false);
        bShowMouseCursor = false;
        SetInputMode(FInputModeGameOnly());
    }
}
