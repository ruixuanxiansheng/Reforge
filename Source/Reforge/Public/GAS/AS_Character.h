// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Net/UnrealNetwork.h"//网络相关
#include "AbilitySystemComponent.h"
#include "GameplayEffectExtension.h"
#include "AS_Character.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)


/**
 *
 */
UCLASS()
class REFORGE_API UAS_Character : public UAttributeSet
{
	GENERATED_BODY()

public:
    // 构造函数
	UAS_Character();


	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_HP )
	FGameplayAttributeData HP;
	ATTRIBUTE_ACCESSORS(UAS_Character, HP)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_MAXHP )
	FGameplayAttributeData MAXHP;
	ATTRIBUTE_ACCESSORS(UAS_Character, MAXHP)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Stamina )
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UAS_Character, Stamina)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_MAXStamina )
	FGameplayAttributeData MAXStamina;
	ATTRIBUTE_ACCESSORS(UAS_Character, MAXStamina)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Load )
	FGameplayAttributeData Load;
	ATTRIBUTE_ACCESSORS(UAS_Character, Load)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_MAXLoad )
	FGameplayAttributeData MAXLoad;
	ATTRIBUTE_ACCESSORS(UAS_Character, MAXLoad)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Strength )
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(UAS_Character, Strength)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Endurance )
	FGameplayAttributeData Endurance;
	ATTRIBUTE_ACCESSORS(UAS_Character, Endurance)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Agility )
	FGameplayAttributeData Agility;
	ATTRIBUTE_ACCESSORS(UAS_Character, Agility)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Charm )
	FGameplayAttributeData Charm;
	ATTRIBUTE_ACCESSORS(UAS_Character, Charm)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Luck )
	FGameplayAttributeData Luck;
	ATTRIBUTE_ACCESSORS(UAS_Character, Luck)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Metabolism )
	FGameplayAttributeData Metabolism;
	ATTRIBUTE_ACCESSORS(UAS_Character, Metabolism)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_MetabolicConsumptionBonus )
	FGameplayAttributeData MetabolicConsumptionBonus;
	ATTRIBUTE_ACCESSORS(UAS_Character, MetabolicConsumptionBonus)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Hunger )
	FGameplayAttributeData Hunger;
	ATTRIBUTE_ACCESSORS(UAS_Character, Hunger)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_HungerThres )
	FGameplayAttributeData HungerThres;
	ATTRIBUTE_ACCESSORS(UAS_Character, HungerThres)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Thirst )
	FGameplayAttributeData Thirst;
	ATTRIBUTE_ACCESSORS(UAS_Character, Thirst)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_ThirstThres )
	FGameplayAttributeData ThirstThres;
	ATTRIBUTE_ACCESSORS(UAS_Character, ThirstThres)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_BodyTemp )
	FGameplayAttributeData BodyTemp;
	ATTRIBUTE_ACCESSORS(UAS_Character, BodyTemp)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_BodyTempLowThres )
	FGameplayAttributeData BodyTempLowThres;
	ATTRIBUTE_ACCESSORS(UAS_Character, BodyTempLowThres)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_BodyTempHighThres )
	FGameplayAttributeData BodyTempHighThres;
	ATTRIBUTE_ACCESSORS(UAS_Character, BodyTempHighThres)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Hygiene )
	FGameplayAttributeData Hygiene;
	ATTRIBUTE_ACCESSORS(UAS_Character, Hygiene)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_HygieneThres )
	FGameplayAttributeData HygieneThres;
	ATTRIBUTE_ACCESSORS(UAS_Character, HygieneThres)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Gold )
	FGameplayAttributeData Gold;
	ATTRIBUTE_ACCESSORS(UAS_Character, Gold)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="角色属性",ReplicatedUsing=OnRep_Diamond )
	FGameplayAttributeData Diamond;
	ATTRIBUTE_ACCESSORS(UAS_Character, Diamond)


	//GetLifetimeReplicatedProps函数用于设置属性的网络复制
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_HP(const FGameplayAttributeData& OldHP);
	UFUNCTION()
	void OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP);
	UFUNCTION()
	void OnRep_Stamina(const FGameplayAttributeData& OldStamina);
	UFUNCTION()
	void OnRep_MAXStamina(const FGameplayAttributeData& OldMAXStamina);
	UFUNCTION()
	void OnRep_Load(const FGameplayAttributeData& OldLoad);
	UFUNCTION()
	void OnRep_MAXLoad(const FGameplayAttributeData& OldMAXLoad);
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldStrength);
	UFUNCTION()
	void OnRep_Endurance(const FGameplayAttributeData& OldEndurance);
	UFUNCTION()
	void OnRep_Agility(const FGameplayAttributeData& OldAgility);
	UFUNCTION()
	void OnRep_Charm(const FGameplayAttributeData& OldCharm);
	UFUNCTION()
	void OnRep_Luck(const FGameplayAttributeData& OldLuck);
	UFUNCTION()
	void OnRep_Metabolism(const FGameplayAttributeData& OldMetabolism);
	UFUNCTION()
	void OnRep_MetabolicConsumptionBonus(const FGameplayAttributeData& OldMetabolicConsumptionBonus);
	UFUNCTION()
	void OnRep_Hunger(const FGameplayAttributeData& OldHunger);
	UFUNCTION()
	void OnRep_HungerThres(const FGameplayAttributeData& OldHungerThres);
	UFUNCTION()
	void OnRep_Thirst(const FGameplayAttributeData& OldThirst);
	UFUNCTION()
	void OnRep_ThirstThres(const FGameplayAttributeData& OldThirstThres);
	UFUNCTION()
	void OnRep_BodyTemp(const FGameplayAttributeData& OldBodyTemp);
	UFUNCTION()
	void OnRep_BodyTempLowThres(const FGameplayAttributeData& OldBodyTempLowThres);
	UFUNCTION()
	void OnRep_BodyTempHighThres(const FGameplayAttributeData& OldBodyTempHighThres);
	UFUNCTION()
	void OnRep_Hygiene(const FGameplayAttributeData& OldHygiene);
	UFUNCTION()
	void OnRep_HygieneThres(const FGameplayAttributeData& OldHygieneThres);
	UFUNCTION()
	void OnRep_Gold(const FGameplayAttributeData& OldGold);
	UFUNCTION()
	void OnRep_Diamond(const FGameplayAttributeData& OldDiamond);

	// Pre Attribute Change
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	// Post Attribute Change
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	//Post Gameplay Effect Execute
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData &Data) override;
};
