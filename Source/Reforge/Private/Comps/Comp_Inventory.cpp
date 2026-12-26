// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_Inventory.h"

// Sets default values for this component's properties
UComp_Inventory::UComp_Inventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	SetIsReplicatedByDefault(true); // 设置组件默认启用网络同步

	//初始化InventoryShortcuts
	for(int32 i=0;i<MaxInventoryShortcuts;i++){
		InventoryShortcuts.Add(NAME_None);
	}
}


// Called when the game starts
void UComp_Inventory::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UComp_Inventory::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//Gets the lifetime replicated properties for this component

void UComp_Inventory::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UComp_Inventory, Inventory);
}

//通过ItemID获取物品，返回数组索引号
int32 UComp_Inventory::GetItemById(FName ItemID,FInventory& ItemOut) const
{
	//通过Lambda表达式查询物品索引号
	int32 ItemIndex = Inventory.IndexOfByPredicate([ItemID](const FInventory& Item) { return Item.ItemID == ItemID; });
	if (ItemIndex != INDEX_NONE)
	{
		ItemOut = Inventory[ItemIndex];
	}
	else
	{
		ItemOut = FInventory(); // 如果没有找到物品，返回一个默认的 FInventory 对象
	}
	return ItemIndex;
}


//通过物品类型获取物品，返回数组索引号
int32 UComp_Inventory::GetItemByType(FGameplayTag ItemType, FInventory& ItemOut) const
{
	//通过Lambda表达式查询物品索引号
	int32 ItemIndex = Inventory.IndexOfByPredicate([ItemType](const FInventory& Item) { return Item.ItemType == ItemType; });
	if (ItemIndex != INDEX_NONE)
	{
		ItemOut = Inventory[ItemIndex];
	}
	else
	{
		ItemOut = FInventory(); // 如果没有找到物品，返回一个默认的 FInventory 对象
	}
	return ItemIndex;
}


//移除物品 RemoveItem
int32 UComp_Inventory::RemoveItem(FName ItemID, int32 Removed_Amount)
{
	FInventory ItemOut;
	int32 Index = GetItemById(ItemID, ItemOut);
	if (Index != INDEX_NONE)
	{
		FInventory& Item = Inventory[Index];
		Item.Amount -= Removed_Amount;
		if (Item.Amount <= 0)
		{
			Inventory.RemoveAt(Index);
			return 0;
		}
		return Item.Amount; // 返回剩余数量
	}
	else return 0;
}

//添加物品 AddItem
int32 UComp_Inventory::AddItem(FName ItemID, FGameplayTag ItemType, int32 Added_Amount)
{
	FInventory ItemOut;
	int32 Index = GetItemById(ItemID, ItemOut);
	//如果物品已经存在，则添加数量
	if (Index != INDEX_NONE)
	{
		FInventory& Item = Inventory[Index];
		Item.Amount += Added_Amount;
		return Item.Amount; // 添加成功，返回物品数量
	}
	//如果物品不存在，则添加物品
	else
	{
		FInventory NewItem;
		NewItem.ItemID = ItemID;
		NewItem.ItemType = ItemType;
		NewItem.Amount = Added_Amount;
		Inventory.Add(NewItem);
		return Added_Amount; // 添加成功，返回物品数量
	}
}

//添加物品数据到缓存 AddInventoryDataCache
void UComp_Inventory::Client_AddInventoryDataCache_Implementation(
	FName ItemID,
	UTexture2D* ItemIcon,
	float ItemWeight,
	FGameplayTag ItemType,
	const FText& ItemDetails)
{
	FInventoryDataCache DataCache;
	DataCache.ItemIcon = ItemIcon;
	DataCache.ItemWeight = ItemWeight;
	DataCache.ItemType = ItemType;
	DataCache.ItemDetails = ItemDetails;
	InventoryDataCache.Add(ItemID, DataCache);
}

//丢弃物品 Server_DropItem
void UComp_Inventory::Server_DropItem_Implementation(FName ItemID,
													TSubclassOf<class AItem> ItemClass,
													FVector DropLocation,
													FRotator DropRotation,
												    int32 Dropped_Amount)
{
	RemoveItem(ItemID, Dropped_Amount);
	FTransform DropTransform= FTransform(DropRotation, DropLocation, FVector(1.0f));
	AItem* Item = GetWorld()->SpawnActorDeferred<AItem>(ItemClass, DropTransform);

	if (Item)
	{
		Item->ItemID = ItemID;
		Item->FinishSpawning(DropTransform);
	}

}

void UComp_Inventory::OnRep_Inventory()
{
	OnInventoryChanged.Broadcast();
}

//使用物品 UseItem
void UComp_Inventory::Server_UseItem_Implementation(FName ItemID, TSubclassOf<class AItem> ItemClass, int32 Used_Amount)
{
	RemoveItem(ItemID, Used_Amount);
	AItem* Item = GetWorld()->SpawnActor<AItem>(ItemClass, FVector::ZeroVector, FRotator::ZeroRotator);
	Item->UseItem(GetOwner());
	//Item->Destroy();
}

//设置背包快捷栏的物品ID
void UComp_Inventory::SetInventoryShortcuts(FName ItemID,int32 ShortcutIndex)
{
	if (ShortcutIndex >= 0 && ShortcutIndex < MaxInventoryShortcuts && InventoryShortcuts.IsValidIndex(ShortcutIndex))
	{
		InventoryShortcuts[ShortcutIndex] = ItemID;
	}
}
