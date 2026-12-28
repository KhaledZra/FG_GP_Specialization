// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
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
	
public:
	UFUNCTION(BlueprintPure)
	float  GetNeedValue(FGameplayTag Tag) const;
	
	UFUNCTION(BlueprintCallable)
	void ApplyNeedDelta(FGameplayTag Tag, float Delta); 
	
	
private:
	void DecayNeed(float DeltaTime);
};
