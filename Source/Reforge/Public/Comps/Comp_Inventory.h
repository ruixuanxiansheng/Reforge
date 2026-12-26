// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameplayTagContainer.h"
#include "Item/Item.h"
#include "Engine/Texture2D.h"
#include "Comp_Inventory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

USTRUCT(BlueprintType)
struct FInventory   //F为结构体前缀
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品ID"))
	FName ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="数量"))
	int32 Amount = 0;

	//物品耐久度
	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="耐久度"))
	int32 Durability = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品类型"))
	FGameplayTag ItemType;
};

//背包图片，重量，物品类型本地缓存数据结构体
USTRUCT(BlueprintType)
struct FInventoryDataCache
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品图标"))
	UTexture2D* ItemIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品重量"))
	float ItemWeight = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品类型"))
	FGameplayTag ItemType;

	//物品详情
	UPROPERTY(EditAnywhere, BlueprintReadWrite,meta=(DisplayName="物品详情"))
	FText ItemDetails;
};

UCLASS( BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REFORGE_API UComp_Inventory : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UComp_Inventory();

	UPROPERTY(BlueprintAssignable,meta=(DisplayName="当背包改变时"))
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "背包",Replicated,meta=(DisplayName="背包"), ReplicatedUsing=OnRep_Inventory)
	TArray<FInventory> Inventory;

	//背包快捷物品栏最大长度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "背包",meta=(DisplayName="背包快捷物品栏最大长度"))
	int32 MaxInventoryShortcuts=10;

	//背包快捷物品栏数组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "背包",meta=(DisplayName="背包快捷物品栏"))
	TArray<FName> InventoryShortcuts;

	UFUNCTION()
	void OnRep_Inventory();

	//物品本地缓存TMap<Key,Value>，Key为物品ID，Value为物品数据缓存结构体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "背包",meta=(DisplayName="物品本地缓存"))
	TMap<FName, FInventoryDataCache> InventoryDataCache;

	//Gets the lifetime replicated properties for this component
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//通过ItemID获取物品，返回数组索引号
	UFUNCTION(BlueprintCallable, Category = "背包",meta=(ReturnDisplayName="物品索引号",DisplayName="通过物品ID查询物品"))
	int32 GetItemById(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="物品") FInventory& ItemOut) const;


	//通过物品类型获取物品，返回数组索引号
	UFUNCTION(BlueprintCallable, Category = "背包",meta=(ReturnDisplayName="物品索引号",DisplayName="通过物品类型查询物品"))
	int32 GetItemByType(
		UPARAM(DisplayName="物品类型") FGameplayTag ItemType,
		UPARAM(DisplayName="物品") FInventory& ItemOut) const;


	//移除物品 RemoveItem
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="移除物品", ReturnDisplayName="物品数量"))
	int32 RemoveItem(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="移除数量") int32 Removed_Amount);

	//添加物品 AddItem
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="添加物品", ReturnDisplayName="物品数量"))
	int32 AddItem(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="物品类型") FGameplayTag ItemType,
		UPARAM(DisplayName="物品数量") int32 Added_Amount
		);

	//添加物品数据到缓存 AddInventoryDataCache
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="添加物品缓存"),Client, Reliable)
	void Client_AddInventoryDataCache(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="物品图标") UTexture2D* ItemIcon,
		UPARAM(DisplayName="物品重量") float ItemWeight,
		UPARAM(DisplayName="物品类型") FGameplayTag ItemType,
		UPARAM(DisplayName="物品详情") const FText& ItemDetails);

	//丢弃物品 DropItem
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="丢弃物品"),Server, Reliable)
	void Server_DropItem(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="物品类") TSubclassOf<class AItem> ItemClass,
		UPARAM(DisplayName="物品丢弃的位置") FVector DropLocation,
		UPARAM(DisplayName="物品丢弃的旋转") FRotator DropRotation,
		UPARAM(DisplayName="丢弃数量") int32 Dropped_Amount);

	//使用物品 UseItem
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="使用物品"),Server, Reliable)
	void Server_UseItem(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="物品类") TSubclassOf<class AItem> ItemClass,
		UPARAM(DisplayName="使用数量") int32 Used_Amount);


	//设置背包快捷栏的物品ID
	UFUNCTION(BlueprintCallable, Category = "背包", meta=(DisplayName="设置背包快捷栏物品ID"))
	void SetInventoryShortcuts(
		UPARAM(DisplayName="物品ID") FName ItemID,
		UPARAM(DisplayName="快捷物品栏索引") int32 ShortCutIndex);
};
