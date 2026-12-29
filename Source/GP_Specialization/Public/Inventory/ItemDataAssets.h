// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAssets.generated.h"


UENUM(BlueprintType)
enum class EEquipmentSlot : uint8
{
	None,
	Weapon,
	Helmet,
	Chest,
	Boots
};

UENUM(BlueprintType)
enum class EAttributeType : uint8
{
	Strength,
	Agility,
	Vitality
};

USTRUCT(BlueprintType)
struct FStatModifier
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EAttributeType Attribute = EAttributeType::Strength;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Value = 0.f;
};

UCLASS()
class GP_SPECIALIZATION_API UItemDataAssets : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UTexture2D> ItemIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Width = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Height = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 BasePrice = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EEquipmentSlot EquipmentSlot = EEquipmentSlot::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FStatModifier> Modifiers;
};
