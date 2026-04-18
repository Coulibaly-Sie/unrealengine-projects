#include "AIPatrolCharacter.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"

AAIPatrolCharacter::AAIPatrolCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    CurrentState = EAIState::Patrol;
    CurrentPatrolIndex = 0;
    TargetActor = nullptr;

    // Setup perception
    PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));

    // Config vue
    UAISenseConfig_Sight* SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->SightRadius = SightRadius;
    SightConfig->LoseSightRadius = SightRadius + 100.f;
    SightConfig->PeripheralVisionAngleDegrees = 60.f;
    SightConfig->SetMaxAge(5.f);
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    PerceptionComponent->ConfigureSense(*SightConfig);

    // Config ouie
    UAISenseConfig_Hearing* HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
    HearingConfig->HearingRange = HearingRange;
    HearingConfig->SetMaxAge(3.f);
    HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
    HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
    PerceptionComponent->ConfigureSense(*HearingConfig);

    PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
    PerceptionComponent->OnPerceptionUpdated.AddDynamic(this, &AAIPatrolCharacter::OnPerceptionUpdated);

    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
}

void AAIPatrolCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Lancer la patrouille au demarrage
    if (PatrolPoints.Num() > 0)
    {
        MoveToNextWaypoint();
    }
}

void AAIPatrolCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // En mode Chase, verifier si on est a portee d'attaque
    if (CurrentState == EAIState::Chase && TargetActor)
    {
        if (IsInAttackRange())
        {
            SetAIState(EAIState::Attack);
        }
    }
}

void AAIPatrolCharacter::MoveToNextWaypoint()
{
    if (PatrolPoints.Num() == 0) return;

    AAIController* AIController = Cast<AAIController>(GetController());
    if (!AIController) return;

    AActor* TargetPoint = PatrolPoints[CurrentPatrolIndex];
    if (TargetPoint)
    {
        AIController->MoveToActor(TargetPoint, 50.f);
        // Passer au point suivant (boucle)
        CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
    }
}

void AAIPatrolCharacter::SetAIState(EAIState NewState)
{
    if (CurrentState == NewState) return;

    CurrentState = NewState;

    switch (CurrentState)
    {
    case EAIState::Patrol:
        GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
        TargetActor = nullptr;
        MoveToNextWaypoint();
        break;

    case EAIState::Investigate:
        GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed * 1.3f;
        break;

    case EAIState::Chase:
        GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
        break;

    case EAIState::Attack:
        // On s'arrete pour attaquer
        GetCharacterMovement()->StopMovementImmediately();
        break;
    }
}

void AAIPatrolCharacter::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
    for (AActor* Actor : UpdatedActors)
    {
        if (!Actor) continue;

        // Verifier si l'acteur est percu (vue active)
        FActorPerceptionBlueprintInfo PerceptionInfo;
        PerceptionComponent->GetActorsPerception(Actor, PerceptionInfo);

        bool bCurrentlySensed = false;
        for (const FAIStimulus& Stimulus : PerceptionInfo.LastSensedStimuli)
        {
            if (Stimulus.WasSuccessfullySensed())
            {
                bCurrentlySensed = true;
                break;
            }
        }

        if (bCurrentlySensed)
        {
            TargetActor = Actor;

            if (CurrentState == EAIState::Patrol || CurrentState == EAIState::Investigate)
            {
                SetAIState(EAIState::Chase);
            }
        }
        else if (Actor == TargetActor)
        {
            // On a perdu de vue la cible
            SetAIState(EAIState::Investigate);
        }
    }
}

bool AAIPatrolCharacter::IsInAttackRange() const
{
    if (!TargetActor) return false;
    float Distance = FVector::Dist(GetActorLocation(), TargetActor->GetActorLocation());
    return Distance <= AttackRange;
}
