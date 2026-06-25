// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/InventoryViewModel.h"
#include "Items/ItemViewModel.h"

void UInventoryViewModel::SetItems(const TArray<TObjectPtr<UItemViewModel>>& NewValue)
{
	// One broadcast for the whole array; the ListView re-syncs its entries.
	UE_MVVM_SET_PROPERTY_VALUE(Items, NewValue);
}
