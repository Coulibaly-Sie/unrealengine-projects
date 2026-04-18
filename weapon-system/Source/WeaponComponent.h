#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponComponent.generated.h"

// Composant attache au Character pour gerer l'inventaire d'armes
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WEAPONSYSTEM_API UWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWeaponComponent();

    virtual void BeginPlay() override;

    // Changer d'arme par index
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void SwitchWeapon(int32 Index);

    // Faire defiler les armes (scroll wheel)
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void NextWeapon();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void PreviousWeapon();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void EquipWeapon(class ABaseWeapon* NewWeapon);

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void DropWeapon();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void FireCurrentWeapon();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void StopFireCurrentWeapon();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void ReloadCurrentWeapon();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    class ABaseWeapon* GetCurrentWeapon() const { return CurrentWeapon; }

    // Socket sur le Character ou attacher l'arme
    UPROPERTY(EditDefaultsOnly, Category = "Weapon")
    FName WeaponSocketName = TEXT("hand_r");

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    TArray<class ABaseWeapon*> Weapons;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    class ABaseWeapon* CurrentWeapon;

    int32 CurrentWeaponIndex;
};
