# AI Patrol System - UE5

Systeme d'IA de patrouille avec machine a etats et Behavior Trees pour Unreal Engine 5.

## Fonctionnalites

- **Machine a etats** : 4 etats (Patrol, Investigate, Chase, Attack)
- **Perception** : Vue (AIPerceptionComponent sight) + ouie (hearing)
- **Behavior Tree** : tache custom `BTTask_MoveToPatrolPoint` pour le BT
- **GameMode** : spawn automatique des ennemis avec respawn timer

## Structure

```
Source/
  AIPatrolCharacter.h / .cpp        - Personnage IA avec perception et state machine
  BTTask_MoveToPatrolPoint.h / .cpp - Noeud BT pour la patrouille
  AIGameMode.h / .cpp               - GameMode avec spawn/respawn ennemis
```

## Integration

1. Copier les sources dans ton projet, adapter `AIPATROL_API`
2. Ajouter dans `[NomProjet].Build.cs` les modules : `"AIModule"`, `"NavigationSystem"`, `"GameplayTasks"`
3. Creer un Blueprint `BP_AIPatrolCharacter` heritant de `AAIPatrolCharacter`
4. Dans le niveau, placer des `TargetPoint` actors comme patrol points et les assigner dans le tableau `PatrolPoints`
5. Creer un Behavior Tree avec le noeud `BTTask_MoveToPatrolPoint`
6. Assigner `AAIGameMode` comme GameMode et remplir `EnemyClass` + `SpawnPoints`

## Schema etats

```
Patrol --> (voit/entend joueur) --> Chase
Chase  --> (assez proche)      --> Attack
Chase  --> (perd de vue)       --> Investigate
Investigate --> (timeout)      --> Patrol
```

## Notes

- Le `NavMesh` doit etre present dans le niveau pour que `MoveToActor` fonctionne
- `SightRadius`, `HearingRange`, `PatrolSpeed`, `ChaseSpeed` sont tous editables dans l'editeur
- Le respawn timer est configurable via `RespawnDelay` dans le GameMode
