// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDataAssets.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, int32, CellIndex);
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Row = 5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Column = 12;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<int32, TObjectPtr<UItemDataAssets>> InventoryItems;
	
public:
	UPROPERTY(BlueprintAssignable)
	FOnInventoryChanged OnInventoryChanged;


public:
	int32 GetRow() const { return Row; }
	int32 GetColumn() const { return Column; }

	int32 GetCapacity() const
	{
		return Row * Column;
	}

	UItemDataAssets* RemoveItem(int32 CellIndex);

	bool AddItem(UItemDataAssets* ItemData, int32 TargetIndex);

	UItemDataAssets* GetItemAtCell(int32 CellIndex) const;
};
