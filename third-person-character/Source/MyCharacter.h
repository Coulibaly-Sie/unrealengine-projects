#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyCharacter.generated.h"

// Personnage principal vue a la troisieme personne
UCLASS()
class MYPROJECT_API AMyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMyCharacter();

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
    virtual void BeginPlay() override;

    // Deplacement
    void MoveForward(float Value);
    void MoveRight(float Value);

    // Sprint
    void StartSprint();
    void StopSprint();

    // On override Jump pour garder la logique custom
    void Jump_Custom();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float WalkSpeed = 400.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float SprintSpeed = 700.f;

    // Sensibilite camera
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float CameraSensitivity = 1.0f;

private:
    // Composants camera
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class UCameraComponent* Camera;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class USpringArmComponent* SpringArm;

    bool bIsSprinting;
};
