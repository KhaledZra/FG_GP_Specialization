#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/ItemDataAssets.h"
#include "CombatComponent.generated.h"

class UInventoryComponent;

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FDungeonRunResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	bool bStarted = false;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	bool bVictory = false;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	bool bClearedTierThree = false;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	int32 RoomsCleared = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	int32 CriticalHits = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	int32 GoldEarned = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	float HealthRemaining = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	TArray<TObjectPtr<UItemDataAssets>> Loot;

	UPROPERTY(BlueprintReadOnly, Category = "Dungeon")
	FString Summary;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCombatComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dungeon")
	TArray<TObjectPtr<UItemDataAssets>> LootPool;

	UFUNCTION(BlueprintCallable, Category = "Dungeon")
	FDungeonRunResult RunDungeon(int32 Tier = 1);

private:
	bool bRunning = false;

	void GiveLoot(UInventoryComponent* PlayerInventory, const TArray<UItemDataAssets*>& ValidItems,
	              const TArray<int32>& FreeCells, FDungeonRunResult& RunResult);
};
