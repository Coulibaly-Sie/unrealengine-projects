#include "BaseWeapon.h"
#include "TimerManager.h"
#include "Engine/World.h"

ABaseWeapon::ABaseWeapon()
{
    PrimaryActorTick.bCanEverTick = false;

    WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
    SetRootComponent(WeaponMesh);

    bIsReloading = false;
}

void ABaseWeapon::BeginPlay()
{
    Super::BeginPlay();
    CurrentAmmo = MaxAmmo;
}

void ABaseWeapon::Fire()
{
    // Les sous-classes implementent le comportement reel
    // Ici on gere juste la consommation d'ammo commune
    if (!CanFire()) return;

    CurrentAmmo--;
    OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);
}

bool ABaseWeapon::CanFire() const
{
    return !bIsReloading && CurrentAmmo > 0;
}

void ABaseWeapon::Reload()
{
    if (bIsReloading || CurrentAmmo == MaxAmmo) return;

    bIsReloading = true;

    // Timer pour simuler le temps de rechargement
    GetWorldTimerManager().SetTimer(
        ReloadTimerHandle,
        this,
        &ABaseWeapon::FinishReload,
        ReloadTime,
        false
    );
}

void ABaseWeapon::FinishReload()
{
    CurrentAmmo = MaxAmmo;
    bIsReloading = false;
    OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);
}
