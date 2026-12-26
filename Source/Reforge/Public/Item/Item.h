// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"
#include "Item.generated.h"

UCLASS()
class REFORGE_API AItem : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItem();

	//物品ID
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="物品", meta=(DisplayName="物品ID"))
	FName ItemID;

	//物品数量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="物品", meta=(DisplayName="物品数量"))
	int32 Amount=1;

	//使用物品
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable, Category="物品", meta=(DisplayName="使用物品"))
	void UseItem(AActor* User);

	//getlifetime replicated properties
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
