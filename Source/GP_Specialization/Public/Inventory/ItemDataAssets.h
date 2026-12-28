// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAssets.generated.h"

/**
 * 
 */
UCLASS()
class GP_SPECIALIZATION_API UItemDataAssets : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FName ItemID;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FText ItemName;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UTexture2D> ItemIcon;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 Width = 1;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 Height = 1;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 BasePrice;
	
};
