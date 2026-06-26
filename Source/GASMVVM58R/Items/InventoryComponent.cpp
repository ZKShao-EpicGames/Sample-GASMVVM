// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/InventoryComponent.h"
#include "Items/ItemDataAsset.h"
#include "Items/InventoryViewModel.h"
#include "Items/ItemViewModel.h"

UInventoryComponent::UInventoryComponent()
{
	// Opt in to InitializeComponent so we can create + wire the viewmodel before BeginPlay.
	bWantsInitializeComponent = true;
}

void UInventoryComponent::InitializeComponent()
{
	Super::InitializeComponent();

	// Create the viewmodel here, before any BeginPlay runs, so the HUD can already pull it
	// (via the pawn's getter) and inject it.
	InventoryVM = NewObject<UInventoryViewModel>(this);

	// Keep the viewmodel in sync with the model, and seed it once from the current entries.
	OnInventoryChanged.AddUniqueDynamic(this, &UInventoryComponent::RebuildViewModel);
	RebuildViewModel();
}

void UInventoryComponent::RebuildViewModel()
{
	TArray<TObjectPtr<UItemViewModel>> NewItems;
	NewItems.Reserve(Entries.Num());

	// Ids still present this pass; anything left out gets dropped from the map below.
	TSet<FName> LiveIds;
	LiveIds.Reserve(Entries.Num());

	for (const FInventoryEntry& Entry : Entries)
	{
		if (!Entry.Item)
		{
			continue;
		}

		const FName ItemId = Entry.Item->ItemId;
		LiveIds.Add(ItemId);

		// Reuse the existing viewmodel for this item if we have one, so its entry
		// widget survives across refreshes. Static fields are set only on creation.
		TObjectPtr<UItemViewModel>& ItemVM = ItemViewModelsById.FindOrAdd(ItemId);
		if (!ItemVM)
		{
			ItemVM = NewObject<UItemViewModel>(InventoryVM);
			ItemVM->SetIcon(Entry.Item->Icon);
			ItemVM->SetName(Entry.Item->Name);
			ItemVM->SetDescription(Entry.Item->Description);
		}

		// SetCount broadcasts only the Count field, and only if it actually changed,
		// so a count bump updates one row in place.
		ItemVM->SetCount(Entry.Count);

		NewItems.Add(ItemVM);
	}

	// Forget viewmodels for items no longer held.
	for (auto It = ItemViewModelsById.CreateIterator(); It; ++It)
	{
		if (!LiveIds.Contains(It.Key()))
		{
			It.RemoveCurrent();
		}
	}

	// The array compares equal when only counts changed (same VM pointers, same order),
	// so SetItems won't re-fire and the ListView is left untouched. On add/remove it
	// re-fires, but unchanged rows keep their pointers and Slate reuses their widgets.
	InventoryVM->SetItems(NewItems);
}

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
