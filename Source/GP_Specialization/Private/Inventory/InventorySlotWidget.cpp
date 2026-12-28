// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventorySlotWidget.h"
#include "Inventory/ItemDataAssets.h"
#include "Inventory/HeldItemWidget.h"
#include "Components/Image.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/DragDropOperation.h"

FReply UInventorySlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InventoryContext && InventoryComponent)
	{
		if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
		{
			if (!InventoryContext->GetHeldItem() && InventoryComponent->GetItemAtCell(CellIndex))
			{
				return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent,
				                                                    this,
				                                                    EKeys::LeftMouseButton
				).NativeReply;
			}
		}
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UInventorySlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
                                                UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
	if (!InventoryContext || !InventoryComponent) return;
	if (!HeldItemWidgetClass) return;

	UHeldItemWidget* DragVisual = CreateWidget<UHeldItemWidget>(GetOwningPlayer(), HeldItemWidgetClass);

	if (!DragVisual) return;
	if (!InventoryContext->PickupItem(InventoryComponent, CellIndex))
		return;
	OutOperation = NewObject<UDragDropOperation>(this);

	DragVisual->SetItemImage(InventoryContext->GetHeldItem());
	OutOperation->DefaultDragVisual = DragVisual;
	OutOperation->Pivot = EDragPivot::CenterCenter;

	SetItem(InventoryComponent->GetItemAtCell(CellIndex));
}

bool UInventorySlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                        UDragDropOperation* InOperation)
{
	if (!InOperation || !InventoryComponent || !InventoryContext) return false;

	if (InventoryContext->PlaceItem(InventoryComponent, CellIndex))
	{
		SetItem(InventoryComponent->GetItemAtCell(CellIndex));
		InventoryContext->ClearHeldItem();
		return true;
	}
	return false;
}

void UInventorySlotWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);
	if (!InOperation || !InventoryContext || !InventoryComponent) return;
	if (!InventoryContext->RetunrHeldItem()) return;

	SetItem(InventoryComponent->GetItemAtCell(CellIndex));
}


void UInventorySlotWidget::SetItem(UItemDataAssets* ItemAsset)
{
	if (!ItemImage) return;
	//Updates the slot appearance based on the provided item
	if (ItemAsset)
	{
		ItemImage->SetBrushFromTexture(ItemAsset->ItemIcon, true);
		ItemImage->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		ItemImage->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UInventorySlotWidget::SetCellIndex(int32 NewCellIndex)
{
	CellIndex = NewCellIndex;
}
