#include "BTTask_MoveToPatrolPoint.h"
#include "AIPatrolCharacter.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Navigation/PathFollowingComponent.h"

UBTTask_MoveToPatrolPoint::UBTTask_MoveToPatrolPoint()
{
    NodeName = TEXT("Move To Patrol Point");
    // Cette tache peut durer plusieurs frames
    bNotifyTick = false;
}

EBTNodeResult::Type UBTTask_MoveToPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController)
    {
        return EBTNodeResult::Failed;
    }

    AAIPatrolCharacter* PatrolChar = Cast<AAIPatrolCharacter>(AIController->GetPawn());
    if (!PatrolChar)
    {
        return EBTNodeResult::Failed;
    }

    // Recuperer l'index depuis le Blackboard
    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    if (!Blackboard)
    {
        return EBTNodeResult::Failed;
    }

    // Lancer le deplacement vers le prochain waypoint
    PatrolChar->MoveToNextWaypoint();

    // On retourne InProgress, le BT attend que le mouvement soit termine
    // Le AIController notifiera via OnMoveCompleted
    return EBTNodeResult::InProgress;
}

void UBTTask_MoveToPatrolPoint::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
    Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);

    // Nettoyer si besoin quand la tache se termine (succes ou echec)
    if (TaskResult == EBTNodeResult::Aborted)
    {
        AAIController* AIController = OwnerComp.GetAIOwner();
        if (AIController)
        {
            AIController->StopMovement();
        }
    }
}
