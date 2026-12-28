// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryComponent.h"
#include "InventoryContext.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "InventorySlotWidget.generated.h"

/**
 * 
 */
class UImage;
class UItemDataAssets;
class UHeldItemWidget;

UCLASS()
class GP_SPECIALIZATION_API UInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> ItemImage;
	

	UPROPERTY()
	TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY()
	int32 CellIndex = -1;
	
	UPROPERTY(EditDefaultsOnly, Category="Inventory")
	TSubclassOf<UHeldItemWidget> HeldItemWidgetClass;



private:
	UPROPERTY()
	TObjectPtr<UInventoryContext> InventoryContext;

protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry,const FDragDropEvent& InDragDropEvent,UDragDropOperation* InOperation) override;
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	

public:
	void SetItem(UItemDataAssets* ItemAsset);

	void SetCellIndex(int32 NewCellIndex);

	void SetInventoryComponent(TObjectPtr<UInventoryComponent> inventoryComponent)
	{
		InventoryComponent = inventoryComponent;
	}

	void SetInventoryContext(TObjectPtr<UInventoryContext> inventoryContext)
	{
		InventoryContext = inventoryContext;
	}
	
};
