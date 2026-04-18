#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

// Delegate pour notifier l'UI quand les munitions changent
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAmmoChanged, int32, CurrentAmmo, int32, MaxAmmo);

UCLASS(Abstract)
class WEAPONSYSTEM_API ABaseWeapon : public AActor
{
    GENERATED_BODY()

public:
    ABaseWeapon();

    // Interface principale
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    virtual void Fire();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void Reload();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    bool CanFire() const;

    // Getters
    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentAmmo() const { return CurrentAmmo; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetMaxAmmo() const { return MaxAmmo; }

    UFUNCTION(BlueprintPure, Category = "Weapon")
    FString GetWeaponName() const { return WeaponName; }

    // Delegate ammo
    UPROPERTY(BlueprintAssignable, Category = "Weapon|Events")
    FOnAmmoChanged OnAmmoChanged;

protected:
    virtual void BeginPlay() override;

    // Fin du rechargement
    void FinishReload();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Stats")
    FString WeaponName = TEXT("BaseWeapon");

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Stats")
    float Damage = 25.f;

    // Coups par seconde
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Stats")
    float FireRate = 5.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon|Ammo")
    int32 MaxAmmo = 30;

    UPROPERTY(BlueprintReadOnly, Category = "Weapon|Ammo")
    int32 CurrentAmmo;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Stats")
    float ReloadTime = 2.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|Mesh")
    USkeletalMeshComponent* WeaponMesh;

    bool bIsReloading;
    FTimerHandle ReloadTimerHandle;
};
