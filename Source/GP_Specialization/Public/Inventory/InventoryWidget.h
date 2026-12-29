// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HeldItemWidget.h"
#include "InventoryComponent.h"
#include "InventoryContext.h"
#include "Blueprint/UserWidget.h"
#include "Components/UniformGridPanel.h"
#include "InventoryWidget.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EInventoryPosition : uint8
{
	Left,
	Right,
	Center 
};


UCLASS()
class GP_SPECIALIZATION_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> GridPanel;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UInventorySlotWidget> SlotWidget;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UHeldItemWidget> HeldItemWidgetClass;


	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInventoryComponent> InventoryComponent;

	
private:
	UPROPERTY()
	TObjectPtr<UInventoryContext> InventoryContext; 


private:
	void GenerateGrid();
	
	UFUNCTION()
	void HandleInventoryChanged(int32 CellIndex);

public:
	UFUNCTION(BlueprintCallable)
	void SetInventory(UInventoryComponent* NewInventoryComponent);
	
	UFUNCTION(BlueprintCallable)
	void SetInventoryPosition(EInventoryPosition NewInventoryPosition);
	
	UFUNCTION(BlueprintCallable)
	void SetInventoryContext(UInventoryContext* NewInventoryContext);
};
