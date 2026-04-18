# Third Person Character - UE5

Systeme de personnage vue troisieme personne en C++ pour Unreal Engine 5.

## Fonctionnalites

- Deplacement avant/arriere et lateral avec orientation automatique vers la direction de mouvement
- Sprint (Shift) avec changement de vitesse via `CharacterMovementComponent`
- Camera avec SpringArm et lag pour un mouvement fluide
- Saut classique
- Menu pause avec Escape (necessite un widget Blueprint)

## Structure

```
Source/
  MyCharacter.h / .cpp       - Personnage principal avec camera et mouvements
  MyPlayerController.h / .cpp - Controller avec gestion souris et pause
```

## Integration dans un projet UE5

1. Copier les fichiers `.h` et `.cpp` dans le dossier `Source/[NomDuProjet]/` de ton projet
2. Remplacer `MYPROJECT_API` par le nom de ton projet en majuscules suivi de `_API`
3. Dans l'editeur UE5 : cree un Blueprint heritant de `AMyCharacter` et assigne-le comme pawn par defaut dans le GameMode
4. Dans **Project Settings > Input**, ajouter les axes :
   - `MoveForward` : W (+1), S (-1)
   - `MoveRight` : D (+1), A (-1)
   - `Turn` : souris X
   - `LookUp` : souris Y
   - Actions : `Jump` (espace), `Sprint` (shift gauche), `Pause` (echap)
5. Assigner `AMyPlayerController` comme PlayerController dans le GameMode

## Notes

- `WalkSpeed` et `SprintSpeed` sont exposees dans l'editeur (EditAnywhere)
- Le menu pause necessite un widget Blueprint assigne dans `PauseMenuClass`
- Compatible Enhanced Input avec modifications mineures
