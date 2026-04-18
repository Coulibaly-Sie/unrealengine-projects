#include "RifleWeapon.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "GameFramework/DamageType.h"

ARifleWeapon::ARifleWeapon()
{
    WeaponName = TEXT("Assault Rifle");
    Damage = 20.f;
    FireRate = 10.f; // 10 coups par seconde
    MaxAmmo = 30;
    ReloadTime = 2.2f;

    bIsFiring = false;
}

void ARifleWeapon::Fire()
{
    if (!CanFire())
    {
        // Son chargeur vide si le joueur appuie sur tir sans munitions
        if (CurrentAmmo == 0 && EmptyMagSound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, EmptyMagSound, GetActorLocation());
        }
        return;
    }

    // Consomme une munition via la classe parent
    Super::Fire();

    UWorld* World = GetWorld();
    if (!World) return;

    // Position de depart du rayon depuis le socket MuzzleFlash
    FVector MuzzleLocation = WeaponMesh->GetSocketLocation(MuzzleSocketName);
    FRotator MuzzleRotation = WeaponMesh->GetSocketRotation(MuzzleSocketName);
    FVector TraceEnd = MuzzleLocation + MuzzleRotation.Vector() * TraceRange;

    // LineTrace pour detecter les hits
    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);
    QueryParams.AddIgnoredActor(GetOwner());

    bool bHit = World->LineTraceSingleByChannel(
        HitResult,
        MuzzleLocation,
        TraceEnd,
        ECC_Pawn,
        QueryParams
    );

    if (bHit && HitResult.GetActor())
    {
        // Appliquer les degats via le systeme UE standard
        UGameplayStatics::ApplyPointDamage(
            HitResult.GetActor(),
            Damage,
            MuzzleRotation.Vector(),
            HitResult,
            GetInstigatorController(),
            this,
            UDamageType::StaticClass()
        );
    }

    // Effets visuels et sonores
    if (MuzzleFlashEffect)
    {
        UGameplayStatics::SpawnEmitterAtLocation(
            World,
            MuzzleFlashEffect,
            MuzzleLocation,
            MuzzleRotation
        );
    }

    if (FireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, FireSound, MuzzleLocation);
    }

    // Debug visuel (a desactiver en prod)
    // DrawDebugLine(World, MuzzleLocation, bHit ? HitResult.Location : TraceEnd, FColor::Red, false, 0.5f);
}

void ARifleWeapon::StartFire()
{
    if (bIsFiring) return;
    bIsFiring = true;

    // Premier tir immediat puis timer pour le tir auto
    Fire();

    float TimeBetweenShots = 1.f / FireRate;
    GetWorldTimerManager().SetTimer(
        AutoFireTimerHandle,
        this,
        &ARifleWeapon::AutoFire,
        TimeBetweenShots,
        true
    );
}

void ARifleWeapon::StopFire()
{
    bIsFiring = false;
    GetWorldTimerManager().ClearTimer(AutoFireTimerHandle);
}

void ARifleWeapon::AutoFire()
{
    if (!bIsFiring || !CanFire())
    {
        StopFire();
        return;
    }
    Fire();
}
