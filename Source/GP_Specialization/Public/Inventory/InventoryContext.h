// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDataAssets.h"
#include "Components/ActorComponent.h"
#include "InventoryContext.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API UInventoryContext : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryContext();

private:
	UPROPERTY()
	TObjectPtr<UItemDataAssets> HeldItem = nullptr;

	UPROPERTY()
	TObjectPtr<class UInventoryComponent> SourceInventory = nullptr;

	int32 OriginalCellIndex = -1;

public:
	UItemDataAssets* GetHeldItem() const { return HeldItem; }
	
	bool PickupItem(UInventoryComponent* InventoryComponent, int32 CellIndex);
	
	bool PlaceItem(UInventoryComponent* InventoryComponent, int32 TargetIndex);
	
	void ClearHeldItem();
	
	bool RetunrHeldItem();
};
