// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AbilitySystemComponent.h"
#include "GAS/AS_Character.h"
#include "Comp_Ability.generated.h"


UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REFORGE_API UComp_Ability : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UComp_Ability();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Ability")
	UAbilitySystemComponent* ASC;

	void OnHungerAttributeChanged(const FOnAttributeChangeData& Data);
	void OnThirstAttributeChanged(const FOnAttributeChangeData& Data);
	void OnBodyTempAttributeChanged(const FOnAttributeChangeData& Data);
	void OnHygieneAttributeChanged(const FOnAttributeChangeData& Data);
	void OnHPAttributeChanged(const FOnAttributeChangeData& Data);
	void OnStaminaAttributeChanged(const FOnAttributeChangeData& Data);
	void OnLoadAttributeChanged(const FOnAttributeChangeData& Data);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当饥饿值改变时"))
	void OnHungerChanged(float Hunger);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当口渴值改变时"))
	void OnThirstChanged(float Thirst);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当体温值改变时"))
	void OnBodyTempChanged(float BodyTemp);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当卫生值改变时"))
	void OnHygieneChanged(float Hygiene);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当生命值改变时"))
	void OnHPChanged(float HP);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当体力值改变时"))
	void OnStaminaChanged(float Stamina);

	//监听变量“当负重值改变时”
	UFUNCTION(BlueprintImplementableEvent, Category = "Ability", meta = (DisplayName = "当负重值改变时"))
	void OnLoadChanged(float Load);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
