// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/InventoryComponent.h"
#include "Items/ItemDataAsset.h"

int32 UInventoryComponent::IndexOfItem(const UItemDataAsset* Item) const
{
	if (!Item)
	{
		return INDEX_NONE;
	}
	return Entries.IndexOfByPredicate([Item](const FInventoryEntry& Entry)
	{
		return Entry.Item && Entry.Item->ItemId == Item->ItemId;
	});
}

void UInventoryComponent::AddItem(UItemDataAsset* Item, int32 Count)
{
	if (!Item || Count <= 0)
	{
		return;
	}

	const int32 Index = IndexOfItem(Item);
	if (Index != INDEX_NONE)
	{
		Entries[Index].Count += Count;
	}
	else
	{
		FInventoryEntry NewEntry;
		NewEntry.Item = Item;
		NewEntry.Count = Count;
		Entries.Add(NewEntry);
	}

	OnInventoryChanged.Broadcast();
}

void UInventoryComponent::RemoveItem(UItemDataAsset* Item, int32 Count)
{
	if (!Item || Count <= 0)
	{
		return;
	}

	const int32 Index = IndexOfItem(Item);
	if (Index == INDEX_NONE)
	{
		return;
	}

	Entries[Index].Count -= Count;
	if (Entries[Index].Count <= 0)
	{
		Entries.RemoveAt(Index);
	}

	OnInventoryChanged.Broadcast();
}
