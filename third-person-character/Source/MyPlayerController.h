#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

UCLASS()
class MYPROJECT_API AMyPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AMyPlayerController();

    virtual void SetupInputComponent() override;

protected:
    virtual void BeginPlay() override;

    // Gestion pause
    void TogglePauseMenu();

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class UUserWidget> PauseMenuClass;

private:
    bool bIsPaused;
    class UUserWidget* PauseMenuWidget;
};
