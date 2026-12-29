// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "AiAdvisor.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EResourceType : uint8
{
	Gold = 0,
	Food = 1,
};

USTRUCT(BlueprintType)
struct FResourceCost
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EResourceType ResourceType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Amount;
};

USTRUCT(BlueprintType)
struct FGameAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ActionName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FResourceCost> ResourceCosts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeRequired;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float UtilityScore;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Benefit;
};

USTRUCT(BlueprintType)
struct FGameStateData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CurrentGold;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RemainingTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CurrentFood;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxFood;
};

UCLASS(Blueprintable, BlueprintType)
class GP_SPECIALIZATION_API UAiAdvisor : public UObject
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Methods")
	void EvaluateActions(FGameStateData GameData);
	
	UFUNCTION(BlueprintCallable, Category = "Methods")
	void CalculateUtility(FGameStateData GameData);
	
	UFUNCTION(BlueprintCallable, Category = "Methods")
	FGameAction GetBestAction();
	
	float CalculateResourceCost(FGameAction Action, FGameStateData GameData);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	TArray<FGameAction> Actions;
	
	
	TArray<FGameAction> AvailableActions;
	
};
