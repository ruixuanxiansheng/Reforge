// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AS_Character.h"



UAS_Character::UAS_Character()
{
	// --- 生存属性 ---
	InitHP(100.0f);                     // 生命值
	InitMAXHP(100.0f);                  // 最大生命值

	// --- 体力属性 ---
	InitStamina(100.0f);                // 体力
	InitMAXStamina(100.0f);             // 最大体力

	// --- 负重属性 ---
	InitLoad(0.0f);                     // 当前负重
	InitMAXLoad(1000.0f);                 // 最大负重

	// --- 基础属性 ---
	InitStrength(5.0f);                // 力量
	InitEndurance(5.0f);               // 耐力
	InitAgility(5.0f);                 // 敏捷
	InitCharm(5.0f);                    // 魅力
	InitLuck(5.0f);                     // 幸运

	// --- 代谢属性 ---
	InitMetabolism(1.0f);               // 基础代谢（每秒增加饥饿值）
	InitMetabolicConsumptionBonus(1.2f); // 代谢消耗加成

	// --- 饥饿属性 ---
	InitHunger(1.0f);                   // 饥饿值
	InitHungerThres(0.2f);             // 饥饿危险阈值（低于此值触发debuff）

	// --- 口渴属性 ---
	InitThirst(1.0f);                   // 口渴值
	InitThirstThres(0.2f);             // 口渴危险阈值

	// --- 体温属性 ---
	InitBodyTemp(37.0f);                // 体温（正常37℃）
	InitBodyTempLowThres(35.0f);        // 体温低温阈值（低于35℃持续伤害）
	InitBodyTempHighThres(38.5f);       // 体温高温阈值（高于39℃持续伤害）

	// --- 卫生属性 ---
	InitHygiene(1.0f);                // 卫生值
	InitHygieneThres(0.3f);            // 卫生危险阈值（低于30感染风险+50%）

	// --- 货币属性 ---
	InitGold(0.0f);                     // 金币
	InitDiamond(0.0f);                  // 钻石
}

void UAS_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, HP, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, MAXHP, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Stamina, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, MAXStamina, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Load, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, MAXLoad, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Strength, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Endurance, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Agility, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Charm, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Luck, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Metabolism, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, MetabolicConsumptionBonus, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Hunger, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, HungerThres, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Thirst, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, ThirstThres, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, BodyTemp, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, BodyTempLowThres, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, BodyTempHighThres, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Hygiene, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, HygieneThres, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Gold, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UAS_Character, Diamond, COND_None, REPNOTIFY_Always);
}

void UAS_Character::OnRep_HP(const FGameplayAttributeData& OldHP)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, HP, OldHP);
}

void UAS_Character::OnRep_MAXHP(const FGameplayAttributeData& OldMAXHP)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, MAXHP, OldMAXHP);
}

void UAS_Character::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Stamina, OldStamina);
}

void UAS_Character::OnRep_MAXStamina(const FGameplayAttributeData& OldMAXStamina)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, MAXStamina, OldMAXStamina);
}

void UAS_Character::OnRep_Load(const FGameplayAttributeData& OldLoad)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Load, OldLoad);
}

void UAS_Character::OnRep_MAXLoad(const FGameplayAttributeData& OldMAXLoad)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, MAXLoad, OldMAXLoad);
}

void UAS_Character::OnRep_Strength(const FGameplayAttributeData& OldStrength)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Strength, OldStrength);
}

void UAS_Character::OnRep_Endurance(const FGameplayAttributeData& OldEndurance)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Endurance, OldEndurance);
}

void UAS_Character::OnRep_Agility(const FGameplayAttributeData& OldAgility)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Agility, OldAgility);
}

void UAS_Character::OnRep_Charm(const FGameplayAttributeData& OldCharm)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Charm, OldCharm);
}

void UAS_Character::OnRep_Luck(const FGameplayAttributeData& OldLuck)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Luck, OldLuck);
}

void UAS_Character::OnRep_Metabolism(const FGameplayAttributeData& OldMetabolism)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Metabolism, OldMetabolism);
}

void UAS_Character::OnRep_MetabolicConsumptionBonus(const FGameplayAttributeData& OldMetabolicConsumptionBonus)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, MetabolicConsumptionBonus, OldMetabolicConsumptionBonus);
}

void UAS_Character::OnRep_Hunger(const FGameplayAttributeData& OldHunger)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Hunger, OldHunger);
}

void UAS_Character::OnRep_HungerThres(const FGameplayAttributeData& OldHungerThres)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, HungerThres, OldHungerThres);
}

void UAS_Character::OnRep_Thirst(const FGameplayAttributeData& OldThirst)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Thirst, OldThirst);
}

void UAS_Character::OnRep_ThirstThres(const FGameplayAttributeData& OldThirstThres)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, ThirstThres, OldThirstThres);
}

void UAS_Character::OnRep_BodyTemp(const FGameplayAttributeData& OldBodyTemp)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, BodyTemp, OldBodyTemp);
}

void UAS_Character::OnRep_BodyTempLowThres(const FGameplayAttributeData& OldBodyTempLowThres)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, BodyTempLowThres, OldBodyTempLowThres);
}

void UAS_Character::OnRep_BodyTempHighThres(const FGameplayAttributeData& OldBodyTempHighThres)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, BodyTempHighThres, OldBodyTempHighThres);
}

void UAS_Character::OnRep_Hygiene(const FGameplayAttributeData& OldHygiene)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Hygiene, OldHygiene);
}

void UAS_Character::OnRep_HygieneThres(const FGameplayAttributeData& OldHygieneThres)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, HygieneThres, OldHygieneThres);
}

void UAS_Character::OnRep_Gold(const FGameplayAttributeData& OldGold)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Gold, OldGold);
}

void UAS_Character::OnRep_Diamond(const FGameplayAttributeData& OldDiamond)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UAS_Character, Diamond, OldDiamond);
}

// Pre Attribute Change
void UAS_Character::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);

    if(Attribute == GetHungerAttribute())
    {
        // Clamp Hunger value between 0.0 and 1.0
        NewValue = FMath::Clamp(NewValue, 0.0f, 1.0f);
    }
    if(Attribute == GetHPAttribute())
    {
        // Clamp ThirstThres value between 0.0 and 1.0
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMAXHP());
    }
    if(Attribute == GetThirstAttribute())
    {
        // Clamp Thirst value between 0.0 and 1.0
        NewValue = FMath::Clamp(NewValue, 0.0f, 1.0f);
    }
    if(Attribute == GetHygieneAttribute())
    {
        // Clamp Hygiene value between 0.0 and 1.0
        NewValue = FMath::Clamp(NewValue, 0.0f, 1.0f);
    }
    if(Attribute == GetStaminaAttribute())
    {
        // Clamp Stamina value between 0.0 and MAXStamina
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMAXStamina());
    }
    if(Attribute == GetLoadAttribute())
    {
        // Clamp Load value between 0.0 and MAXLoad
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMAXLoad());
    }

}

// Post Attribute Change
void UAS_Character::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
    Super::PostAttributeChange(Attribute, OldValue, NewValue);
}

//Post Gameplay Effect Execute
void UAS_Character::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    //钳住Thirst值0-1
    if(Data.EvaluatedData.Attribute == GetThirstAttribute())
    {
        Thirst.SetBaseValue(FMath::Clamp(Thirst.GetBaseValue(), 0.0f, 1.0f));
    }
    if(Data.EvaluatedData.Attribute == GetHungerAttribute())
    {
        Hunger.SetBaseValue(FMath::Clamp(Hunger.GetBaseValue(), 0.0f, 1.0f));
    }
    if(Data.EvaluatedData.Attribute == GetHPAttribute())
    {
        HP.SetBaseValue(FMath::Clamp(HP.GetBaseValue(), 0.0f, GetMAXHP()));
    }
    if(Data.EvaluatedData.Attribute == GetHygieneAttribute())
    {
        Hygiene.SetBaseValue(FMath::Clamp(Hygiene.GetBaseValue(), 0.0f, 1.0f));
    }
    if(Data.EvaluatedData.Attribute == GetStaminaAttribute())
    {
        Stamina.SetBaseValue(FMath::Clamp(Stamina.GetBaseValue(), 0.0f, GetMAXStamina()));
    }
    if(Data.EvaluatedData.Attribute == GetLoadAttribute())
    {
        Load.SetBaseValue(FMath::Clamp(Load.GetBaseValue(), 0.0f, GetMAXLoad()));
    }

}
