// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "NiagaraSystem.h"
#include "WeaponDataAsset.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EFireMode : uint8
{
    Single,
    Automatic,
    Burst
};

UCLASS()
class STEALTHMISSION_API UWeaponDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
    // Тег текущего оружия — единая точка правды для анимации, GAS-способностей, UI
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    FGameplayTag WeaponTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
    FText DisplayName;

    // Статик-меш подходит для пистолета без анимируемых частей (затвор и т.д. — позже Skeletal Mesh)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
    TObjectPtr<UStaticMesh> WeaponMesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
    FName AttachSocketName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
    FName MuzzleSocketName; // для трейса/спавна эффекта выстрела

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
    UNiagaraSystem* MuzzleFlashEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuals")
    UNiagaraSystem* BulletTracerEffect;

    // Класс слоя анимации — то, что раньше выбиралось через Switch on EWeaponType
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    TSubclassOf<UAnimInstance> AnimLayerClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    UAnimMontage* FireMontage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    UAnimMontage* ReloadMontage; // длительность = длительность монтажа

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    EFireMode FireMode;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float RateOfFire; // выстрелов в секунду, либо RPM

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float BaseDamage;

    // --- Fire modes ---
    // Выстрелов за одну активацию в режиме Burst
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Fire", meta = (ClampMin = "1"))
    int32 BurstCount = 3;

    // Пауза после очереди в режиме Burst, сек (сверх обычного интервала между выстрелами)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Fire", meta = (ClampMin = "0.0"))
    float BurstCooldown = 0.3f;

    // --- Pellets (shotgun) ---
    // Дробинок за выстрел. 1 = обычная пуля
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Pellets", meta = (ClampMin = "1"))
    int32 PelletsPerShot = 1;

    // Конус разлёта дробинок вокруг направления выстрела, градусы. Не зависит от прицеливания
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Pellets", meta = (ClampMin = "0.0"))
    float PelletSpreadAngle = 0.f;

    // --- Damage ---
    // Множитель урона от дистанции: X = см, Y = множитель. Пусто = без спада
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage")
    TObjectPtr<class UCurveFloat> DamageFalloffCurve = nullptr;

    // Множитель урона по зоне попадания (Hit.Zone.Head = 3 и т.д.). Зоны, которых нет в списке, = 1
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage", meta = (Categories = "Hit.Zone"))
    TMap<FGameplayTag, float> HitZoneDamageMultipliers;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
    int32 MagazineSize;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
    int32 MaxReserveAmmo;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
    USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
    USoundBase* EmptyMagazineSound;

    // Громкость шума выстрела для AI Hearing: умножает радиус слуха бота и сравнивается с LoudNoiseThreshold. 0 = выстрел не слышен
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound", meta = (ClampMin = "0.0"))
    float NoiseLoudness = 2.0f;

    // Громкость шума в точке попадания пули (стена, пол). Боты рядом с местом удара слышат его даже при глушителе. 0 = без шума
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound", meta = (ClampMin = "0.0"))
    float ImpactNoiseLoudness = 0.6f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
    USoundBase* ReloadSound;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float Range = 5000.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    TEnumAsByte<ETraceTypeQuery> TraceChannel = TraceTypeQuery1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float HipFireSpreadAngle = 5.0f;   // градусы конуса разброса от бедра

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    float AimSpreadAngle = 0.2f;       // почти точный выстрел при прицеливании

    // Задел под раздел 17.7 — способности оружия, пока не используются
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
    TSubclassOf<class UGameplayAbility> FireAbility;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
    TSubclassOf<class UGameplayAbility> AimAbility;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
    TSubclassOf<class UGameplayAbility> ReloadAbility;
};
