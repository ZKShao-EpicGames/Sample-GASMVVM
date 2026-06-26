// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameplayEffectUIData.h"
#include "GameplayEffects/GameplayEffectPositiveType.h"
#include "GameplayEffectUIData_IconAndText.generated.h"

class UTexture2D;

/**
 * Gameplay effect UI data carrying an icon, name and description (mirrors the engine's
 * UGameplayEffectUIData_TextOnly, with more fields). Add this as a component on any
 * GameplayEffect you want shown in the HUD; the AbilitySystemComponent detects it via FindComponent.
 */
UCLASS(DisplayName = "UI Data (Icon and Text)")
class GASMVVM58R_API UGameplayEffectUIData_IconAndText : public UGameplayEffectUIData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Data)
	FText Name;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Data, meta = (MultiLine = "true"))
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Data)
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Data)
	EGameplayEffectPositiveType PositiveType = EGameplayEffectPositiveType::Neutral;
};
