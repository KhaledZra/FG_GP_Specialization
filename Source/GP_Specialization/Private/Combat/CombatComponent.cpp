#include "Combat/CombatComponent.h"
#include "RunRules.h"
#include "GameFramework/Actor.h"
#include "Inventory/InventoryComponent.h"
#include "Stats/StatsComponent.h"
#include "core/DungeonGameplayTags.h"

float DungeonRunRules::RollCriticalChance()
{
	return FMath::RandHelper(1000000) / 1000000.f;
}

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

FDungeonRunResult UCombatComponent::RunDungeon(int32 Tier)
{
	FDungeonRunResult RunResult;
	AActor* OwnerActor = GetOwner();
	if (bRunning || !IsValid(OwnerActor) || Tier < 1 || Tier > 3)
	{
		RunResult.Summary = TEXT("Invalid owner, busy or tier outside 1-3.");
		return RunResult;
	}

	UStatsComponent* Stats = OwnerActor->FindComponentByClass<UStatsComponent>();
	UInventoryComponent* PlayerInventory = OwnerActor->FindComponentByClass<UInventoryComponent>();
	if (!IsValid(Stats) || !IsValid(PlayerInventory))
	{
		RunResult.Summary = TEXT("Add Stats and Inventory to the same actor.");
		return RunResult;
	}

	const float StartHealth = Stats->GetNeedValue(DungeonTags::Need_Health);
	RunResult.HealthRemaining = StartHealth;
	if (StartHealth <= 0.f)
	{
		RunResult.Summary = TEXT("Recover health before leaving home.");
		return RunResult;
	}

	TArray<UItemDataAssets*> ValidItems;
	for (const TObjectPtr<UItemDataAssets>& Entry : LootPool)
	{
		if (IsValid(Entry.Get())) ValidItems.Add(Entry.Get());
	}
	if (ValidItems.IsEmpty())
	{
		RunResult.Summary = TEXT("Set Combat > Loot Pool to at least one item asset.");
		return RunResult;
	}
	TArray<int32> FreeCells;
	for (int32 Cell = 0; Cell < PlayerInventory->GetCapacity() && FreeCells.Num() < 2; Cell++)
	{
		if (!PlayerInventory->GetItemAtCell(Cell)) FreeCells.Add(Cell);
	}
	if (FreeCells.IsEmpty())
	{
		RunResult.Summary = TEXT("Free one inventory cell before leaving.");
		return RunResult;
	}

	bRunning = true;

	const FDerivedStats PlayerStats = Stats->GetDerivedStats();
	const DungeonRunRules::Result Run = DungeonRunRules::Simulate(Tier, StartHealth, PlayerStats.Attack,
	                                                              PlayerStats.Defense, PlayerStats.CriticalChance);
	RunResult.bStarted = true;
	RunResult.RoomsCleared = Run.Cleared;
	RunResult.CriticalHits = Run.CriticalHits;
	RunResult.bVictory = Run.Cleared == 3;
	RunResult.bClearedTierThree = RunResult.bVictory && Tier == 3;
	Stats->ApplyNeedDelta(DungeonTags::Need_Health, Run.Health - StartHealth);
	RunResult.HealthRemaining = Stats->GetNeedValue(DungeonTags::Need_Health);
	RunResult.GoldEarned = Run.Gold;
	if (RunResult.bVictory)
	{
		GiveLoot(PlayerInventory, ValidItems, FreeCells, RunResult);
	}
	bRunning = false;

	RunResult.Summary = FString::Printf(TEXT("Tier %d | %s | Rooms %d/3 | HP %.1f | Crits %d | Gold %d | Items %d"),
	                                    Tier, RunResult.bVictory ? TEXT("Victory") : TEXT("Defeat"),
	                                    RunResult.RoomsCleared,
	                                    RunResult.HealthRemaining, RunResult.CriticalHits, RunResult.GoldEarned,
	                                    RunResult.Loot.Num());
	UE_LOG(LogTemp, Display, TEXT("%s"), *RunResult.Summary);
	return RunResult;
}

void UCombatComponent::GiveLoot(UInventoryComponent* PlayerInventory, const TArray<UItemDataAssets*>& ValidItems,
                                const TArray<int32>& FreeCells, FDungeonRunResult& RunResult)
{
	const int32 Count = FMath::RandRange(1, FreeCells.Num());
	for (int32 Index = 0; Index < Count; Index++)
	{
		UItemDataAssets* Item = ValidItems[FMath::RandHelper(ValidItems.Num())];
		if (PlayerInventory->AddItem(Item, FreeCells[Index])) RunResult.Loot.Add(Item);
	}
}
