// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_Ability.h"

// Sets default values for this component's properties
UComp_Ability::UComp_Ability()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UComp_Ability::BeginPlay()
{
	Super::BeginPlay();

	// ...

	if(ASC){
		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetHungerAttribute())
		.AddUObject(this, &UComp_Ability::OnHungerAttributeChanged);

		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetThirstAttribute())
		.AddUObject(this, &UComp_Ability::OnThirstAttributeChanged);

		//监听体温值，卫生值
		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetBodyTempAttribute())
		.AddUObject(this, &UComp_Ability::OnBodyTempAttributeChanged);

		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetHygieneAttribute())
		.AddUObject(this, &UComp_Ability::OnHygieneAttributeChanged);

		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetHPAttribute())
		.AddUObject(this, &UComp_Ability::OnHPAttributeChanged);

		//监听体力值
		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetStaminaAttribute())
		.AddUObject(this, &UComp_Ability::OnStaminaAttributeChanged);

		//监听负重值
		ASC->GetGameplayAttributeValueChangeDelegate(UAS_Character::GetLoadAttribute())
		.AddUObject(this, &UComp_Ability::OnLoadAttributeChanged);
	}
}

void UComp_Ability::OnHungerAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnHungerChanged(Data.NewValue);
}

void UComp_Ability::OnThirstAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnThirstChanged(Data.NewValue);
}

void UComp_Ability::OnBodyTempAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnBodyTempChanged(Data.NewValue);
}

void UComp_Ability::OnHygieneAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnHygieneChanged(Data.NewValue);
}

void UComp_Ability::OnHPAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnHPChanged(Data.NewValue);
}

void UComp_Ability::OnStaminaAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnStaminaChanged(Data.NewValue);
}

void UComp_Ability::OnLoadAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnLoadChanged(Data.NewValue);
}

// Called every frame
void UComp_Ability::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
