# Weapon System - UE5

Systeme d'armes modulaire en C++ pour Unreal Engine 5 avec heritage, LineTrace et composant d'inventaire.

## Fonctionnalites

- **BaseWeapon** : classe abstraite avec gestion munitions, reload timer, delegate UI
- **RifleWeapon** : fusil automatique avec LineTrace, TakeDamage, effets particules/son
- **WeaponComponent** : composant Actor pour gerer un inventaire d'armes, switch, equip, drop

## Structure

```
Source/
  BaseWeapon.h / .cpp      - Classe de base abstraite pour toutes les armes
  RifleWeapon.h / .cpp     - Fusil automatique heritant de BaseWeapon
  WeaponComponent.h / .cpp - Composant a attacher au Character
```

## Integration

1. Copier les sources, adapter `WEAPONSYSTEM_API`
2. Ajouter `UWeaponComponent` a ton Character :
   ```cpp
   UPROPERTY(VisibleAnywhere)
   UWeaponComponent* WeaponComp;
   // Dans le constructeur :
   WeaponComp = CreateDefaultSubobject<UWeaponComponent>(TEXT("WeaponComponent"));
   ```
3. Creer un Blueprint `BP_RifleWeapon` heritant de `ARifleWeapon`, assigner les assets (mesh, sons, particules)
4. Dans le Character, binder les inputs :
   ```cpp
   InputComponent->BindAction("Fire", IE_Pressed, WeaponComp, &UWeaponComponent::FireCurrentWeapon);
   InputComponent->BindAction("Fire", IE_Released, WeaponComp, &UWeaponComponent::StopFireCurrentWeapon);
   InputComponent->BindAction("Reload", IE_Pressed, WeaponComp, &UWeaponComponent::ReloadCurrentWeapon);
   InputComponent->BindAxis("ScrollWheel", WeaponComp, &UWeaponComponent::NextWeapon);
   ```
5. Le delegate `OnAmmoChanged` peut etre bind a un widget pour l'HUD ammo

## Extensibilite

Pour ajouter une nouvelle arme (ex: Shotgun) :
- Creer `ShotgunWeapon.h/.cpp` heritant de `ABaseWeapon`
- Override `Fire()` avec une logique multi-rayon (scatter)
- Aucune modification de `WeaponComponent` requise

## Notes

- `FireRate` est en coups par seconde
- Le socket `hand_r` doit exister sur le Skeletal Mesh du Character
- `MuzzleFlash` est le nom du socket sur le mesh de l'arme pour les effets
