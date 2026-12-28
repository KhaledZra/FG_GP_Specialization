// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/HeldItemWidget.h"
#include "Inventory/ItemDataAssets.h"
#include "Components/Image.h"

void UHeldItemWidget::SetItemImage(UItemDataAssets* ItemAsset)
{
	if (!ItemImage) return;
	
	if (ItemAsset)
	{
		ItemImage->SetBrushFromSoftTexture(ItemAsset->ItemIcon, true);
		ItemImage->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		ItemImage->SetVisibility(ESlateVisibility::Collapsed);
	}
}
		
