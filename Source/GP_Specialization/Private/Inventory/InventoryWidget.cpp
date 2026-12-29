// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryWidget.h"
#include "Inventory/InventorySlotWidget.h"
#include "Components/CanvasPanelSlot.h"
//creating the inventory grid and displays items 
void UInventoryWidget::GenerateGrid()
{
	if (!InventoryComponent) return;
	GridPanel->ClearChildren();

	for (int y = 0; y < InventoryComponent->GetRow(); y++)
	{
		for (int x = 0; x < InventoryComponent->GetColumn(); x++)
		{
			UInventorySlotWidget* NewWidget = CreateWidget<UInventorySlotWidget>(this, SlotWidget);

			if (NewWidget != nullptr)
			{
				GridPanel->AddChildToUniformGrid(NewWidget, y, x);
				int cellIndex = y * InventoryComponent->GetColumn() + x;
				NewWidget->SetCellIndex(cellIndex);
				NewWidget->SetInventoryComponent(InventoryComponent);
				NewWidget->SetInventoryContext(InventoryContext);
				NewWidget->SetItem(InventoryComponent->GetItemAtCell(cellIndex));
			}
		}
	}
}

void UInventoryWidget::HandleInventoryChanged(int32 CellIndex)
{
	if (!InventoryComponent || !GridPanel) return;

	UInventorySlotWidget* Widget = Cast<UInventorySlotWidget>(GridPanel->GetChildAt(CellIndex));
	if (!Widget) return;
	Widget->SetItem(InventoryComponent->GetItemAtCell(CellIndex));
	
}

void UInventoryWidget::SetInventory(UInventoryComponent* NewInventoryComponent)
{
	if (InventoryComponent)
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(
			this, &UInventoryWidget::HandleInventoryChanged);
	}

	InventoryComponent = NewInventoryComponent;

	if (!InventoryComponent) return;

	InventoryComponent->OnInventoryChanged.AddDynamic(
		this, &UInventoryWidget::HandleInventoryChanged);

	GenerateGrid();
}

void UInventoryWidget::SetInventoryPosition(EInventoryPosition NewInventoryPosition)
{
	if (!GridPanel)return;
	if (UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(GridPanel->Slot))
	{
		CanvasPanelSlot->SetAutoSize(true);
		switch (NewInventoryPosition)
		{
		case EInventoryPosition::Left: CanvasPanelSlot->SetAnchors(FAnchors(0.f, 0.5f));
			CanvasPanelSlot->SetAlignment(FVector2D(0.f, 0.5f));
			CanvasPanelSlot->SetPosition(FVector2D(30.f, 0.f));
			break;
		case EInventoryPosition::Right: CanvasPanelSlot->SetAnchors(FAnchors(1.f, 0.5f));
			CanvasPanelSlot->SetAlignment(FVector2D(1.f, 0.5f));
			CanvasPanelSlot->SetPosition(FVector2D(-30.f, 0.f));
			break;
		case EInventoryPosition::Center: CanvasPanelSlot->SetAnchors(FAnchors(0.5f, 0.5f));
			CanvasPanelSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			CanvasPanelSlot->SetPosition(FVector2D(0.f, 0.f));
			break;
		}
	}
}

void UInventoryWidget::SetInventoryContext(UInventoryContext* NewInventoryContext)
{
	InventoryContext = NewInventoryContext;
}
