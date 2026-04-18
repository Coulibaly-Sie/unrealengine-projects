#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Perception/AIPerceptionComponent.h"
#include "AIPatrolCharacter.generated.h"

// Etats possibles de l'IA
UENUM(BlueprintType)
enum class EAIState : uint8
{
    Patrol      UMETA(DisplayName = "Patrol"),
    Investigate UMETA(DisplayName = "Investigate"),
    Chase       UMETA(DisplayName = "Chase"),
    Attack      UMETA(DisplayName = "Attack")
};

UCLASS()
class AIPATROL_API AAIPatrolCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAIPatrolCharacter();

    virtual void Tick(float DeltaTime) override;

    // Appele par le Behavior Tree pour se deplacer vers le prochain point
    UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
    void MoveToNextWaypoint();

    UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
    int32 GetCurrentPatrolIndex() const { return CurrentPatrolIndex; }

    UFUNCTION(BlueprintCallable, Category = "AI|State")
    EAIState GetAIState() const { return CurrentState; }

    UFUNCTION(BlueprintCallable, Category = "AI|State")
    void SetAIState(EAIState NewState);

protected:
    virtual void BeginPlay() override;

    // Callback perception (vue + ouie)
    UFUNCTION()
    void OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);

    // Points de patrouille assignes dans l'editeur
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
    TArray<AActor*> PatrolPoints;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Movement")
    float PatrolSpeed = 200.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Movement")
    float ChaseSpeed = 500.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
    float SightRadius = 1000.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
    float HearingRange = 600.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Combat")
    float AttackRange = 150.f;

private:
    UPROPERTY(VisibleAnywhere, Category = "AI|Perception")
    UAIPerceptionComponent* PerceptionComponent;

    EAIState CurrentState;
    int32 CurrentPatrolIndex;
    AActor* TargetActor;

    // Verifie si on est assez proche pour attaquer
    bool IsInAttackRange() const;
};
