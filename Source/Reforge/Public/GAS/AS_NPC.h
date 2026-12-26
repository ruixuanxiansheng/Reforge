// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemComponent.h"
#include "AS_NPC.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)


/**
 *
 */
UCLASS()
class REFORGE_API UAS_NPC : public UAttributeSet
{
	GENERATED_BODY()

public:
	UAS_NPC();

	// --- 生存属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_HP )
	FGameplayAttributeData HP;
	ATTRIBUTE_ACCESSORS(UAS_NPC, HP)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_MAXHP )
	FGameplayAttributeData MAXHP;
	ATTRIBUTE_ACCESSORS(UAS_NPC, MAXHP)

	// --- 战斗属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Energy )
	FGameplayAttributeData Energy;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Energy)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Defence )
	FGameplayAttributeData Defence;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Defence)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Speed )
	FGameplayAttributeData Speed;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Speed)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_MeleeDamage )
	FGameplayAttributeData MeleeDamage;
	ATTRIBUTE_ACCESSORS(UAS_NPC, MeleeDamage)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_RangedDamage )
	FGameplayAttributeData RangedDamage;
	ATTRIBUTE_ACCESSORS(UAS_NPC, RangedDamage)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_AttackSpeed )
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(UAS_NPC, AttackSpeed)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_CriticalChance )
	FGameplayAttributeData CriticalChance;
	ATTRIBUTE_ACCESSORS(UAS_NPC, CriticalChance)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_CriticalDamage )
	FGameplayAttributeData CriticalDamage;
	ATTRIBUTE_ACCESSORS(UAS_NPC, CriticalDamage)

	// --- 心理属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Fear )
	FGameplayAttributeData Fear;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Fear)

	// --- 感知属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_SightRange )
	FGameplayAttributeData SightRange;
	ATTRIBUTE_ACCESSORS(UAS_NPC, SightRange)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_SightAngle )
	FGameplayAttributeData SightAngle;
	ATTRIBUTE_ACCESSORS(UAS_NPC, SightAngle)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_HearingRange )
	FGameplayAttributeData HearingRange;
	ATTRIBUTE_ACCESSORS(UAS_NPC, HearingRange)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_HearingPrecision )
	FGameplayAttributeData HearingPrecision;
	ATTRIBUTE_ACCESSORS(UAS_NPC, HearingPrecision)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_SmellRange )
	FGameplayAttributeData SmellRange;
	ATTRIBUTE_ACCESSORS(UAS_NPC, SmellRange)

	// --- 生存状态属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Hunger )
	FGameplayAttributeData Hunger;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Hunger)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Thirsty )
	FGameplayAttributeData Thirsty;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Thirsty)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Tired )
	FGameplayAttributeData Tired;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Tired)

	// --- 社交属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Morale )
	FGameplayAttributeData Morale;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Morale)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="NPC属性",ReplicatedUsing=OnRep_Loyalty )
	FGameplayAttributeData Loyalty;
	ATTRIBUTE_ACCESSORS(UAS_NPC, Loyalty)


	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_HP(const FGameplayAttributeData& OldHP);
	UFUNCTION()
	void OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP);
	UFUNCTION()
	void OnRep_Energy(const FGameplayAttributeData& OldEnergy);
	UFUNCTION()
	void OnRep_Defence(const FGameplayAttributeData& OldDefence);
	UFUNCTION()
	void OnRep_Speed(const FGameplayAttributeData& OldSpeed);
	UFUNCTION()
	void OnRep_MeleeDamage(const FGameplayAttributeData& OldMeleeDamage);
	UFUNCTION()
	void OnRep_RangedDamage(const FGameplayAttributeData& OldRangedDamage);
	UFUNCTION()
	void OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed);
	UFUNCTION()
	void OnRep_CriticalChance(const FGameplayAttributeData& OldCriticalChance);
	UFUNCTION()
	void OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage);
	UFUNCTION()
	void OnRep_Fear(const FGameplayAttributeData& OldFear);
	UFUNCTION()
	void OnRep_SightRange(const FGameplayAttributeData& OldSightRange);
	UFUNCTION()
	void OnRep_SightAngle(const FGameplayAttributeData& OldSightAngle);
	UFUNCTION()
	void OnRep_HearingRange(const FGameplayAttributeData& OldHearingRange);
	UFUNCTION()
	void OnRep_HearingPrecision(const FGameplayAttributeData& OldHearingPrecision);
	UFUNCTION()
	void OnRep_SmellRange(const FGameplayAttributeData& OldSmellRange);
	UFUNCTION()
	void OnRep_Hunger(const FGameplayAttributeData& OldHunger);
	UFUNCTION()
	void OnRep_Thirsty(const FGameplayAttributeData& OldThirsty);
	UFUNCTION()
	void OnRep_Tired(const FGameplayAttributeData& OldTired);
	UFUNCTION()
	void OnRep_Morale(const FGameplayAttributeData& OldMorale);
	UFUNCTION()
	void OnRep_Loyalty(const FGameplayAttributeData& OldLoyalty);

};
