// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "Inventory/ItemDataAssets.h"
#include "StatsComponent.generated.h"


USTRUCT(BlueprintType)
struct FNeedData
{
	GENERATED_BODY()

	UPROPERTY(editAnywhere, BlueprintReadOnly)
	float CurrentValue = 100.f;
	UPROPERTY(editAnywhere, BlueprintReadOnly)
	float MinValue = 0.f;
	UPROPERTY(editAnywhere, BlueprintReadOnly)
	float MaxValue = 100.f;
	UPROPERTY(editAnywhere, BlueprintReadOnly)
	float DecayRate = 0.f;
};

USTRUCT(BlueprintType)
struct FBaseAttributes
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Strength = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Agility = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Vitality = 10.f;
	
};

USTRUCT(BlueprintType)
struct FDerivedStats 
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Attack = 0.f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Defense = 0.f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CriticalChance = 0.f;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))

class GP_SPECIALIZATION_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UStatsComponent();

protected:
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stats", meta = (AllowPrivateAccess = "true"))
	TMap<FGameplayTag, FNeedData> NeedValues;
	UPROPERTY(VisibleAnywhere, Category = "Stats")
	FBaseAttributes BaseAttributes;
	UPROPERTY(VisibleAnywhere, Category = "Stats")
	FBaseAttributes FinalAttributes;
	UPROPERTY(VisibleAnywhere, Category = "Stats")
	FDerivedStats DerivedStats;
	
public:
	UFUNCTION(BlueprintPure)
	FDerivedStats GetDerivedStats() const { return DerivedStats; }

    UFUNCTION(BlueprintPure)
    FBaseAttributes GetFinalAttributes() const { return FinalAttributes; }

    UFUNCTION(BlueprintPure)
    FBaseAttributes GetBaseAttributes() const { return BaseAttributes; }

    UFUNCTION(BlueprintPure)
	float  GetNeedValue(FGameplayTag Tag) const;
	
	UFUNCTION(BlueprintCallable)
	void ApplyNeedDelta(FGameplayTag Tag, float Delta); 
	UFUNCTION()
	void ApplyEquipmentModifiers(const TArray<FStatModifier>& Modifiers);
	
	
private:
	void DecayNeed(float DeltaTime);
	
	void CalculateDerivedStats();
};
