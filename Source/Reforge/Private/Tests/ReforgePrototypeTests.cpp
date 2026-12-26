#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "Comps/Comp_Inventory.h"
#include "GAS/AS_Character.h"
#include "GAS/AS_NPC.h"
#include "GAS/AS_Vehicle.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReforgeSurvivalTest, "Reforge.Survival.Bounds",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FReforgeSurvivalTest::RunTest(const FString& Parameters)
{
    UAS_Character* Stats = NewObject<UAS_Character>();
    TestEqual(TEXT("Spawn health"), Stats->GetHP(), Stats->GetMAXHP());
    TestTrue(TEXT("Body temperature starts between its thresholds"),
        Stats->GetBodyTempLowThres() < Stats->GetBodyTemp() &&
        Stats->GetBodyTemp() < Stats->GetBodyTempHighThres());

    const auto Check = [this, Stats](const TCHAR* Label, const FGameplayAttribute& Attribute,
        float Value, float Expected)
    {
        Stats->PreAttributeChange(Attribute, Value);
        TestEqual(Label, Value, Expected);
    };
    Check(TEXT("Health cannot go below zero"), Stats->GetHPAttribute(), -10.f, 0.f);
    Check(TEXT("Health cap"), Stats->GetHPAttribute(), 120.f, Stats->GetMAXHP());
    Check(TEXT("Stamina cap"), Stats->GetStaminaAttribute(), 130.f, Stats->GetMAXStamina());
    Check(TEXT("Load cap"), Stats->GetLoadAttribute(), 1200.f, Stats->GetMAXLoad());
    Check(TEXT("Hunger floor"), Stats->GetHungerAttribute(), -0.1f, 0.f);
    Check(TEXT("Thirst cap"), Stats->GetThirstAttribute(), 1.2f, 1.f);
    Check(TEXT("Hygiene within range"), Stats->GetHygieneAttribute(), 0.4f, 0.4f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReforgeNpcVehicleTest, "Reforge.Survival.NpcAndVehicle",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FReforgeNpcVehicleTest::RunTest(const FString& Parameters)
{
    const UAS_NPC* Npc = NewObject<UAS_NPC>();
    const UAS_Vehicle* Vehicle = NewObject<UAS_Vehicle>();
    TestTrue(TEXT("NPC critical chance is a probability"),
        Npc->GetCriticalChance() >= 0.f && Npc->GetCriticalChance() <= 1.f);
    TestTrue(TEXT("Critical multiplier"), Npc->GetCriticalDamage() >= 1.f);
    TestTrue(TEXT("Sight and hearing ranges"), Npc->GetSightRange() > Npc->GetHearingRange());
    TestEqual(TEXT("Starting fuel"), Vehicle->GetFuel(), Vehicle->GetMAXFuel());
    TestTrue(TEXT("Vehicle has available cargo capacity"), Vehicle->GetLoad() < Vehicle->GetMAXLoad());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReforgeInventoryTest, "Reforge.Inventory.Stacks",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FReforgeInventoryTest::RunTest(const FString& Parameters)
{
    UComp_Inventory* Bag = NewObject<UComp_Inventory>();
    const FName Water(TEXT("Water"));
    FInventory Entry{};
    TestEqual(TEXT("Shortcut count"), Bag->InventoryShortcuts.Num(), Bag->MaxInventoryShortcuts);
    TestEqual(TEXT("Unknown item"), Bag->GetItemById(Water, Entry), INDEX_NONE);
    TestEqual(TEXT("First pickup"), Bag->AddItem(Water, FGameplayTag(), 2), 2);
    TestEqual(TEXT("Same item stacks"), Bag->AddItem(Water, FGameplayTag(), 3), 5);
    TestEqual(TEXT("Only one stack"), Bag->Inventory.Num(), 1);
    TestEqual(TEXT("Partial consumption"), Bag->RemoveItem(Water, 2), 3);
    TestEqual(TEXT("Find stack"), Bag->GetItemById(Water, Entry), 0);
    TestEqual(TEXT("Remaining stack amount"), Entry.Amount, 3);
    TestEqual(TEXT("Consume final stack"), Bag->RemoveItem(Water, 3), 0);
    TestEqual(TEXT("Empty stack removed"), Bag->GetItemById(Water, Entry), INDEX_NONE);
    TestEqual(TEXT("Missing stack clears output"), Entry.Amount, 0);
    Bag->SetInventoryShortcuts(Water, 0);
    if (Bag->InventoryShortcuts.IsValidIndex(0))
    {
        TestEqual(TEXT("Shortcut holds the item ID"), Bag->InventoryShortcuts[0], Water);
    }
    return true;
}

#endif
