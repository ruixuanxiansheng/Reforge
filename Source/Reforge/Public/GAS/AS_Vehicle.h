// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemComponent.h"
#include "AS_Vehicle.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)


/**
 *
 */
UCLASS()
class REFORGE_API UAS_Vehicle : public UAttributeSet
{
	GENERATED_BODY()

public:
	UAS_Vehicle();

	// --- 生存属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_HP )
	FGameplayAttributeData HP;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, HP)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_MAXHP )
	FGameplayAttributeData MAXHP;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, MAXHP)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_Defense )
	FGameplayAttributeData Defense;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, Defense)

	// --- 动力属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_MaxTorque )
	FGameplayAttributeData MaxTorque;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, MaxTorque)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_MaxRPM )
	FGameplayAttributeData MaxRPM;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, MaxRPM)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_TransmissionEfficiency )
	FGameplayAttributeData TransmissionEfficiency;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, TransmissionEfficiency)

	// --- 操控属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_Steering )
	FGameplayAttributeData Steering;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, Steering)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_Braking )
	FGameplayAttributeData Braking;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, Braking)

	// --- 燃料属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_Fuel )
	FGameplayAttributeData Fuel;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, Fuel)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_MAXFuel )
	FGameplayAttributeData MAXFuel;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, MAXFuel)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_FuelEfficiency )
	FGameplayAttributeData FuelEfficiency;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, FuelEfficiency)

	// --- 载重属性 ---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_Load )
	FGameplayAttributeData Load;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, Load)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_MAXLoad )
	FGameplayAttributeData MAXLoad;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, MAXLoad)

	// --- 耐久属性（按百分比）---
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_BodyEndurance )
	FGameplayAttributeData BodyEndurance;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, BodyEndurance)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_EngineEndurance )
	FGameplayAttributeData EngineEndurance;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, EngineEndurance)

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="载具属性",ReplicatedUsing=OnRep_TireEndurance )
	FGameplayAttributeData TireEndurance;
	ATTRIBUTE_ACCESSORS(UAS_Vehicle, TireEndurance)


	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_HP(const FGameplayAttributeData& OldHP);
	UFUNCTION()
	void OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP);
	UFUNCTION()
	void OnRep_Defense(const FGameplayAttributeData& OldDefense);
	UFUNCTION()
	void OnRep_MaxTorque(const FGameplayAttributeData& OldMaxTorque);
	UFUNCTION()
	void OnRep_MaxRPM(const FGameplayAttributeData& OldMaxRPM);
	UFUNCTION()
	void OnRep_TransmissionEfficiency(const FGameplayAttributeData& OldTransmissionEfficiency);
	UFUNCTION()
	void OnRep_Steering(const FGameplayAttributeData& OldSteering);
	UFUNCTION()
	void OnRep_Braking(const FGameplayAttributeData& OldBraking);
	UFUNCTION()
	void OnRep_Fuel(const FGameplayAttributeData& OldFuel);
	UFUNCTION()
	void OnRep_MAXFuel(const FGameplayAttributeData& OldMAXFuel);
	UFUNCTION()
	void OnRep_FuelEfficiency(const FGameplayAttributeData& OldFuelEfficiency);
	UFUNCTION()
	void OnRep_Load(const FGameplayAttributeData& OldLoad);
	UFUNCTION()
	void OnRep_MAXLoad(const FGameplayAttributeData& OldMAXLoad);
	UFUNCTION()
	void OnRep_BodyEndurance(const FGameplayAttributeData& OldBodyEndurance);
	UFUNCTION()
	void OnRep_EngineEndurance(const FGameplayAttributeData& OldEngineEndurance);
	UFUNCTION()
	void OnRep_TireEndurance(const FGameplayAttributeData& OldTireEndurance);

};
