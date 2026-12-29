// Fill out your copyright notice in the Description page of Project Settings.


#include "Stats/StatsComponent.h"

#include "LandscapeDataAccess.h"
#include "core/DungeonGameplayTags.h"
#include "Equipment/EquipmentComponent.h"
#include "Engine/Engine.h"


UStatsComponent::UStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}


void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();
	
	NeedValues.Add(DungeonTags::Need_Hunger, FNeedData{});
	NeedValues.Add(DungeonTags::Need_Energy, FNeedData{});
	NeedValues.Add(DungeonTags::Need_Health, FNeedData{});
	
	UEquipmentComponent* Equipment = GetOwner()->FindComponentByClass<UEquipmentComponent>();
	
	if (Equipment)
	{
		Equipment->OnEquipmentChanged.AddDynamic(this, &UStatsComponent::ApplyEquipmentModifiers);
		
		ApplyEquipmentModifiers(Equipment->GetEquipmentModifiers());
	}else
	{
		FinalAttributes = BaseAttributes;
		CalculateDerivedStats();
	}
	
}

void UStatsComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	DecayNeed(DeltaTime);
}

float UStatsComponent::GetNeedValue(FGameplayTag Tag) const
{
	const FNeedData* Data = NeedValues.Find(Tag);

	if (Data != nullptr) return Data->CurrentValue;

	return 0.f;
}

void UStatsComponent::ApplyNeedDelta(FGameplayTag Tag, float Delta)
{
	FNeedData* Data = NeedValues.Find(Tag);
	if (!Data) return;

	Delta = Data->CurrentValue + Delta;

	Data->CurrentValue = FMath::Clamp(Delta, Data->MinValue, Data->MaxValue);
}

void UStatsComponent::ApplyEquipmentModifiers(const TArray<FStatModifier>& Modifiers)
{
	FinalAttributes = BaseAttributes;
	
	for (const FStatModifier& Modifier : Modifiers)
	{
		switch (Modifier.Attribute)
		{
		case EAttributeType::Strength:
			FinalAttributes.Strength += Modifier.Value;
			break;
			case EAttributeType::Agility:
			FinalAttributes.Agility += Modifier.Value;
			break;
			case EAttributeType::Vitality:
			FinalAttributes.Vitality += Modifier.Value;
			break;
		}
	}
	CalculateDerivedStats();
}

void UStatsComponent::DecayNeed(float DeltaTime)
{
	ApplyNeedDelta(DungeonTags::Need_Energy, -1 * DeltaTime);
	ApplyNeedDelta(DungeonTags::Need_Health, -1 * DeltaTime);
	ApplyNeedDelta(DungeonTags::Need_Hunger, -1 * DeltaTime);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 0.f, FColor::Cyan, FString::Printf(TEXT("Hunger: %.1f"), GetNeedValue(DungeonTags::Need_Hunger)));
		GEngine->AddOnScreenDebugMessage(2, 0.f, FColor::Cyan, FString::Printf(TEXT("Energy: %.1f"), GetNeedValue(DungeonTags::Need_Energy)));
		GEngine->AddOnScreenDebugMessage(3, 0.f, FColor::Cyan, FString::Printf(TEXT("Health: %.1f"), GetNeedValue(DungeonTags::Need_Health)));
	}
}

void UStatsComponent::CalculateDerivedStats()
{
	DerivedStats.Attack = FinalAttributes.Strength * 2.f;
	DerivedStats.Defense = FinalAttributes.Vitality * 0.5f;
	DerivedStats.CriticalChance = FinalAttributes.Agility * 0.005f;
}
