#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AIGameMode.generated.h"

UCLASS()
class AIPATROL_API AAIGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAIGameMode();

protected:
    virtual void BeginPlay() override;

    // Spawn initial des ennemis
    void SpawnEnemies();

    // Respawn un ennemi apres delai
    void RespawnEnemy();

    // Blueprint assignable : classe de l'ennemi a spawner
    UPROPERTY(EditDefaultsOnly, Category = "AI|Spawn")
    TSubclassOf<class AAIPatrolCharacter> EnemyClass;

    UPROPERTY(EditDefaultsOnly, Category = "AI|Spawn")
    int32 MaxEnemyCount = 5;

    UPROPERTY(EditDefaultsOnly, Category = "AI|Spawn")
    float RespawnDelay = 10.f;

    // Points de spawn places dans le niveau
    UPROPERTY(EditDefaultsOnly, Category = "AI|Spawn")
    TArray<class ATargetPoint*> SpawnPoints;

private:
    int32 ActiveEnemyCount;
    FTimerHandle RespawnTimerHandle;
};
