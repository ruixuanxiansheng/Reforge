// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AS_Vehicle.h"

UAS_Vehicle::UAS_Vehicle()
{
	// --- 生存属性 ---
	InitHP(500.0f);                     // 生命值
	InitMAXHP(500.0f);                  // 最大生命值
	InitDefense(20.0f);                 // 防御值

	// --- 动力属性 ---
	InitMaxTorque(300.0f);              // 最大扭矩（N·m）
	InitMaxRPM(6000.0f);                // 最高转速
	InitTransmissionEfficiency(0.85f);  // 传动效率（85%）

	// --- 操控属性 ---
	InitSteering(1.0f);                 // 转向灵敏度
	InitBraking(1.0f);                  // 制动效率

	// --- 燃料属性 ---
	InitFuel(50.0f);                    // 燃料量
	InitMAXFuel(50.0f);                 // 最大燃料量
	InitFuelEfficiency(1.0f);           // 燃油效率

	// --- 载重属性 ---
	InitLoad(0.0f);                     // 当前载重
	InitMAXLoad(500.0f);                // 最大载重（超过会损害悬挂/加速/制动/燃油效率）

	// --- 耐久属性（按百分比）---
	InitBodyEndurance(1.0f);          // 结构耐久度
	InitEngineEndurance(1.0f);        // 发动机耐久度
	InitTireEndurance(1.0f);          // 轮胎耐久度
}

void UAS_Vehicle::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, HP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, MAXHP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, Defense, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, MaxTorque, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, MaxRPM, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, TransmissionEfficiency, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, Steering, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, Braking, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, Fuel, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, MAXFuel, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, FuelEfficiency, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, Load, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, MAXLoad, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, BodyEndurance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, EngineEndurance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_Vehicle, TireEndurance, COND_None, REPNOTIFY_Always);
}

void UAS_Vehicle::OnRep_HP(const FGameplayAttributeData& OldHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, HP, OldHP);
}

void UAS_Vehicle::OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, MAXHP, OldMAXHP);
}

void UAS_Vehicle::OnRep_Defense(const FGameplayAttributeData& OldDefense)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, Defense, OldDefense);
}

void UAS_Vehicle::OnRep_MaxTorque(const FGameplayAttributeData& OldMaxTorque)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, MaxTorque, OldMaxTorque);
}

void UAS_Vehicle::OnRep_MaxRPM(const FGameplayAttributeData& OldMaxRPM)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, MaxRPM, OldMaxRPM);
}

void UAS_Vehicle::OnRep_TransmissionEfficiency(const FGameplayAttributeData& OldTransmissionEfficiency)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, TransmissionEfficiency, OldTransmissionEfficiency);
}

void UAS_Vehicle::OnRep_Steering(const FGameplayAttributeData& OldSteering)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, Steering, OldSteering);
}

void UAS_Vehicle::OnRep_Braking(const FGameplayAttributeData& OldBraking)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, Braking, OldBraking);
}

void UAS_Vehicle::OnRep_Fuel(const FGameplayAttributeData& OldFuel)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, Fuel, OldFuel);
}

void UAS_Vehicle::OnRep_MAXFuel(const FGameplayAttributeData& OldMAXFuel)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, MAXFuel, OldMAXFuel);
}

void UAS_Vehicle::OnRep_FuelEfficiency(const FGameplayAttributeData& OldFuelEfficiency)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, FuelEfficiency, OldFuelEfficiency);
}

void UAS_Vehicle::OnRep_Load(const FGameplayAttributeData& OldLoad)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, Load, OldLoad);
}

void UAS_Vehicle::OnRep_MAXLoad(const FGameplayAttributeData& OldMAXLoad)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, MAXLoad, OldMAXLoad);
}

void UAS_Vehicle::OnRep_BodyEndurance(const FGameplayAttributeData& OldBodyEndurance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, BodyEndurance, OldBodyEndurance);
}

void UAS_Vehicle::OnRep_EngineEndurance(const FGameplayAttributeData& OldEngineEndurance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, EngineEndurance, OldEngineEndurance);
}

void UAS_Vehicle::OnRep_TireEndurance(const FGameplayAttributeData& OldTireEndurance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Vehicle, TireEndurance, OldTireEndurance);
}
