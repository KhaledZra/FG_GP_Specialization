// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HeldItemWidget.generated.h"

class UImage;
/**
 * 
 */
class UItemDataAssets;

UCLASS()
class GP_SPECIALIZATION_API UHeldItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> ItemImage;

public:
	void SetItemImage(UItemDataAssets* ItemAsset);
};
