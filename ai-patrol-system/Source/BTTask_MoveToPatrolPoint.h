#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_MoveToPatrolPoint.generated.h"

// Tache BT : deplace l'IA vers le prochain point de patrouille
UCLASS()
class AIPATROL_API UBTTask_MoveToPatrolPoint : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_MoveToPatrolPoint();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

protected:
    // Cle Blackboard qui contient l'index du point actuel
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector PatrolIndexKey;

    // Rayon d'acceptation pour considerer qu'on est arrive
    UPROPERTY(EditAnywhere, Category = "Patrol")
    float AcceptanceRadius = 50.f;
};
