#include "WeaponComponent.h"
#include "BaseWeapon.h"
#include "RifleWeapon.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"

UWeaponComponent::UWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    CurrentWeapon = nullptr;
    CurrentWeaponIndex = -1;
}

void UWeaponComponent::BeginPlay()
{
    Super::BeginPlay();

    // Si des armes ont ete assignees, equiper la premiere automatiquement
    if (Weapons.Num() > 0)
    {
        SwitchWeapon(0);
    }
}

void UWeaponComponent::SwitchWeapon(int32 Index)
{
    if (!Weapons.IsValidIndex(Index)) return;
    if (Index == CurrentWeaponIndex) return;

    // Cacher l'arme actuelle
    if (CurrentWeapon)
    {
        CurrentWeapon->SetActorHiddenInGame(true);
        CurrentWeapon->SetActorEnableCollision(false);
    }

    CurrentWeaponIndex = Index;
    CurrentWeapon = Weapons[Index];

    if (CurrentWeapon)
    {
        // Attacher au socket de la main du Character
        ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
        if (OwnerCharacter)
        {
            CurrentWeapon->AttachToComponent(
                OwnerCharacter->GetMesh(),
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                WeaponSocketName
            );
        }

        CurrentWeapon->SetActorHiddenInGame(false);
        CurrentWeapon->SetActorEnableCollision(true);
    }
}

void UWeaponComponent::NextWeapon()
{
    if (Weapons.Num() == 0) return;
    int32 NextIndex = (CurrentWeaponIndex + 1) % Weapons.Num();
    SwitchWeapon(NextIndex);
}

void UWeaponComponent::PreviousWeapon()
{
    if (Weapons.Num() == 0) return;
    int32 PrevIndex = (CurrentWeaponIndex - 1 + Weapons.Num()) % Weapons.Num();
    SwitchWeapon(PrevIndex);
}

void UWeaponComponent::EquipWeapon(ABaseWeapon* NewWeapon)
{
    if (!NewWeapon) return;

    // Ajouter a l'inventaire si pas deja dedans
    if (!Weapons.Contains(NewWeapon))
    {
        Weapons.Add(NewWeapon);
    }

    // Equiper directement
    int32 Index = Weapons.IndexOfByKey(NewWeapon);
    SwitchWeapon(Index);
}

void UWeaponComponent::DropWeapon()
{
    if (!CurrentWeapon) return;

    // Detacher physiquement l'arme
    CurrentWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    CurrentWeapon->SetActorEnableCollision(true);

    Weapons.RemoveAt(CurrentWeaponIndex);
    CurrentWeapon = nullptr;
    CurrentWeaponIndex = -1;

    // Equiper l'arme suivante si disponible
    if (Weapons.Num() > 0)
    {
        SwitchWeapon(0);
    }
}

void UWeaponComponent::FireCurrentWeapon()
{
    if (!CurrentWeapon) return;

    // Si c'est un rifle, utiliser le tir automatique
    ARifleWeapon* Rifle = Cast<ARifleWeapon>(CurrentWeapon);
    if (Rifle)
    {
        Rifle->StartFire();
    }
    else
    {
        CurrentWeapon->Fire();
    }
}

void UWeaponComponent::StopFireCurrentWeapon()
{
    ARifleWeapon* Rifle = Cast<ARifleWeapon>(CurrentWeapon);
    if (Rifle)
    {
        Rifle->StopFire();
    }
}

void UWeaponComponent::ReloadCurrentWeapon()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->Reload();
    }
}
