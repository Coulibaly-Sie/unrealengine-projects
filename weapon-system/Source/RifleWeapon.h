#pragma once

#include "CoreMinimal.h"
#include "BaseWeapon.h"
#include "RifleWeapon.generated.h"

// Fusil automatique avec LineTrace et tir en rafale
UCLASS()
class WEAPONSYSTEM_API ARifleWeapon : public ABaseWeapon
{
    GENERATED_BODY()

public:
    ARifleWeapon();

    virtual void Fire() override;

    // Demarrer/arreter le tir automatique
    UFUNCTION(BlueprintCallable, Category = "Weapon|Rifle")
    void StartFire();

    UFUNCTION(BlueprintCallable, Category = "Weapon|Rifle")
    void StopFire();

protected:
    // Appele par le timer pour le tir automatique
    void AutoFire();

    UPROPERTY(EditDefaultsOnly, Category = "Weapon|FX")
    class UParticleSystem* MuzzleFlashEffect;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon|FX")
    class USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon|FX")
    class USoundBase* EmptyMagSound;

    // Nom du socket sur le mesh ou sort la balle
    UPROPERTY(EditDefaultsOnly, Category = "Weapon|Rifle")
    FName MuzzleSocketName = TEXT("MuzzleFlash");

    // Portee max du LineTrace
    UPROPERTY(EditDefaultsOnly, Category = "Weapon|Rifle")
    float TraceRange = 5000.f;

private:
    FTimerHandle AutoFireTimerHandle;
    bool bIsFiring;
};
