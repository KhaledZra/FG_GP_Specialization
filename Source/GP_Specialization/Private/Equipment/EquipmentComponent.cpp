#include "Equipment/EquipmentComponent.h"


UEquipmentComponent::UEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool UEquipmentComponent::EquipItem(UItemDataAssets* ItemDataAssets)
{
	if (!ItemDataAssets || ItemDataAssets->EquipmentSlot == EEquipmentSlot::None) return false;

	if (EquipmentSlots.Contains(ItemDataAssets->EquipmentSlot)) return false;

	EquipmentSlots.Add(ItemDataAssets->EquipmentSlot, ItemDataAssets);
	OnEquipmentChanged.Broadcast(GetEquipmentModifiers());
	return true;
}

UItemDataAssets* UEquipmentComponent::UnequipItem(EEquipmentSlot EquipmentSlot)
{
	TObjectPtr<UItemDataAssets>* FoundItem = EquipmentSlots.Find(EquipmentSlot);

	if (!FoundItem) return nullptr;

	UItemDataAssets* Temp = FoundItem->Get();

	EquipmentSlots.Remove(EquipmentSlot);
	OnEquipmentChanged.Broadcast(GetEquipmentModifiers());

	return Temp;
}

UItemDataAssets* UEquipmentComponent::GetEquippedItem(EEquipmentSlot EquipmentSlot) const
{
	const TObjectPtr<UItemDataAssets>* FoundItem = EquipmentSlots.Find(EquipmentSlot);

	if (!FoundItem) return nullptr;

	return FoundItem->Get();
}

TArray<FStatModifier> UEquipmentComponent::GetEquipmentModifiers() const
{
	TArray<FStatModifier> Modifiers;

	for (const auto& Pair : EquipmentSlots)
	{
		if (Pair.Value == nullptr) continue;
		Modifiers.Append(Pair.Value->Modifiers);
	}
	return Modifiers;
}
