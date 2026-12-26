// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AS_NPC.h"

UAS_NPC::UAS_NPC()
{
	// --- 生存属性 ---
	InitHP(100.0f);                     // 生命值
	InitMAXHP(100.0f);                  // 最大生命值

	// --- 战斗属性 ---
	InitEnergy(100.0f);                 // 能量值
	InitDefence(10.0f);                 // 防御值
	InitSpeed(300.0f);                  // 速度值
	InitMeleeDamage(10.0f);             // 近战伤害
	InitRangedDamage(8.0f);             // 远程伤害
	InitAttackSpeed(1.0f);              // 攻击速度
	InitCriticalChance(0.05f);          // 暴击几率（5%）
	InitCriticalDamage(1.5f);           // 暴击伤害（150%）

	// --- 心理属性 ---
	InitFear(0.0f);                     // 恐惧值（>90%显示恐惧图标）

	// --- 感知属性 ---
	InitSightRange(1500.0f);            // 视觉范围
	InitSightAngle(90.0f);              // 视觉角度
	InitHearingRange(800.0f);           // 听觉范围
	InitHearingPrecision(0.5f);         // 听觉精度
	InitSmellRange(500.0f);             // 嗅觉范围

	// --- 生存状态属性 ---
	InitHunger(0.0f);                   // 饥饿值
	InitThirsty(0.0f);                  // 口渴值
	InitTired(0.0f);                    // 疲劳值

	// --- 社交属性 ---
	InitMorale(1.0f);                  // 士气值
	InitLoyalty(1.0f);                 // 忠诚值
}

void UAS_NPC::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, HP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, MAXHP, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Energy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Defence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Speed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, MeleeDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, RangedDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, AttackSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, CriticalChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, CriticalDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Fear, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, SightRange, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, SightAngle, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, HearingRange, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, HearingPrecision, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, SmellRange, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Hunger, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Thirsty, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Tired, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Morale, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAS_NPC, Loyalty, COND_None, REPNOTIFY_Always);
}

void UAS_NPC::OnRep_HP(const FGameplayAttributeData& OldHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, HP, OldHP);
}

void UAS_NPC::OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, MAXHP, OldMAXHP);
}

void UAS_NPC::OnRep_Energy(const FGameplayAttributeData& OldEnergy)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Energy, OldEnergy);
}

void UAS_NPC::OnRep_Defence(const FGameplayAttributeData& OldDefence)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Defence, OldDefence);
}

void UAS_NPC::OnRep_Speed(const FGameplayAttributeData& OldSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Speed, OldSpeed);
}

void UAS_NPC::OnRep_MeleeDamage(const FGameplayAttributeData& OldMeleeDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, MeleeDamage, OldMeleeDamage);
}

void UAS_NPC::OnRep_RangedDamage(const FGameplayAttributeData& OldRangedDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, RangedDamage, OldRangedDamage);
}

void UAS_NPC::OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, AttackSpeed, OldAttackSpeed);
}

void UAS_NPC::OnRep_CriticalChance(const FGameplayAttributeData& OldCriticalChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, CriticalChance, OldCriticalChance);
}

void UAS_NPC::OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, CriticalDamage, OldCriticalDamage);
}

void UAS_NPC::OnRep_Fear(const FGameplayAttributeData& OldFear)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Fear, OldFear);
}

void UAS_NPC::OnRep_SightRange(const FGameplayAttributeData& OldSightRange)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, SightRange, OldSightRange);
}

void UAS_NPC::OnRep_SightAngle(const FGameplayAttributeData& OldSightAngle)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, SightAngle, OldSightAngle);
}

void UAS_NPC::OnRep_HearingRange(const FGameplayAttributeData& OldHearingRange)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, HearingRange, OldHearingRange);
}

void UAS_NPC::OnRep_HearingPrecision(const FGameplayAttributeData& OldHearingPrecision)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, HearingPrecision, OldHearingPrecision);
}

void UAS_NPC::OnRep_SmellRange(const FGameplayAttributeData& OldSmellRange)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, SmellRange, OldSmellRange);
}

void UAS_NPC::OnRep_Hunger(const FGameplayAttributeData& OldHunger)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Hunger, OldHunger);
}

void UAS_NPC::OnRep_Thirsty(const FGameplayAttributeData& OldThirsty)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Thirsty, OldThirsty);
}

void UAS_NPC::OnRep_Tired(const FGameplayAttributeData& OldTired)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Tired, OldTired);
}

void UAS_NPC::OnRep_Morale(const FGameplayAttributeData& OldMorale)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Morale, OldMorale);
}

void UAS_NPC::OnRep_Loyalty(const FGameplayAttributeData& OldLoyalty)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_NPC, Loyalty, OldLoyalty);
}
