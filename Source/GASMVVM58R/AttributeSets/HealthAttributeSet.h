// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "HealthAttributeSet.generated.h"

// Attribute accessors that DON'T need the AbilitySystemComponent type: the attribute
// FGameplayAttribute getter + the current-value getter. We deliberately skip
// GAMEPLAYATTRIBUTE_VALUE_SETTER (it inline-derefs the ASC and would force
// AbilitySystemComponent.h into this header); writes go through the ASC in the .cpp.
#define ATTRIBUTE_ACCESSORS_NOSET(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)

UCLASS()
class GASMVVM58R_API UHealthAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	//~ UAttributeSet
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// Clamp Health into [0, MaxHealth] for EVERY change path. PreAttributeBaseChange
	// catches base writes (ApplyModToAttribute / SetNumericAttributeBase), PreAttributeChange
	// catches current-value recalcs, and PostGameplayEffectExecute clamps after a GE executes.
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	// --- Health ---
	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_NOSET(UHealthAttributeSet, Health)

	// --- MaxHealth ---
	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_NOSET(UHealthAttributeSet, MaxHealth)

protected:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);
};
