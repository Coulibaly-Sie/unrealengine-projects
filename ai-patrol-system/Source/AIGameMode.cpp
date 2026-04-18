#include "AIGameMode.h"
#include "AIPatrolCharacter.h"
#include "Engine/TargetPoint.h"
#include "Engine/World.h"
#include "TimerManager.h"

AAIGameMode::AAIGameMode()
{
    ActiveEnemyCount = 0;
}

void AAIGameMode::BeginPlay()
{
    Super::BeginPlay();
    SpawnEnemies();
}

void AAIGameMode::SpawnEnemies()
{
    if (!EnemyClass) return;

    UWorld* World = GetWorld();
    if (!World) return;

    int32 SpawnCount = FMath::Min(MaxEnemyCount, SpawnPoints.Num());

    for (int32 i = 0; i < SpawnCount; i++)
    {
        if (!SpawnPoints[i]) continue;

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        FVector Location = SpawnPoints[i]->GetActorLocation();
        FRotator Rotation = SpawnPoints[i]->GetActorRotation();

        AAIPatrolCharacter* Enemy = World->SpawnActor<AAIPatrolCharacter>(EnemyClass, Location, Rotation, SpawnParams);
        if (Enemy)
        {
            ActiveEnemyCount++;

            // Quand l'ennemi est detruit, declencher le respawn
            Enemy->OnDestroyed.AddDynamic(this, &AAIGameMode::RespawnEnemy);
        }
    }
}

void AAIGameMode::RespawnEnemy()
{
    ActiveEnemyCount = FMath::Max(0, ActiveEnemyCount - 1);

    // Relancer un spawn apres delai si on est en dessous du max
    if (ActiveEnemyCount < MaxEnemyCount)
    {
        GetWorldTimerManager().SetTimer(
            RespawnTimerHandle,
            this,
            &AAIGameMode::SpawnEnemies,
            RespawnDelay,
            false
        );
    }
}
