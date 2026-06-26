// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "GameplayEffects/GameplayEffectPositiveType.h"
#include "GameplayEffectViewModel.generated.h"

class UTexture2D;

// Pure presentation model for one active gameplay effect. Mirrors UItemViewModel:
// GAS-unaware, populated by the AbilitySystemComponent through the setters.
UCLASS(BlueprintType)
class GASMVVM58R_API UGameplayEffectViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UTexture2D* GetIcon() const { return Icon; }
	void SetIcon(UTexture2D* NewValue);

	FText GetName() const { return Name; }
	void SetName(FText NewValue);

	FText GetDescription() const { return Description; }
	void SetDescription(FText NewValue);

	int32 GetStackCount() const { return StackCount; }
	void SetStackCount(int32 NewValue);

	EGameplayEffectPositiveType GetPositiveType() const { return PositiveType; }
	void SetPositiveType(EGameplayEffectPositiveType NewValue);

	// Cache the duration model the AbilitySystemComponent read from the active effect. The Duration float
	// encodes the GAS convention without needing GAS here: < 0 = infinite, 0 = instant,
	// > 0 = finite seconds. StartWorldTime is in UWorld::GetTimeSeconds() units.
	void InitDuration(float InDuration, float InStartWorldTime);

	// 1.0 = full time remaining, 0.0 = expired. Infinite => always 1.0; Instant => 0.0.
	// Time-based, so it must be re-evaluated to animate (see notes); not a stored field.
	UFUNCTION(BlueprintPure, FieldNotify, Category = "GameplayEffect")
	float GetRemainingDurationPercentage() const;

	// Raw timing for a GPU-driven countdown material (set once; the material's Time node
	// animates from these). Duration encoding: < 0 infinite, 0 instant, > 0 seconds.
	UFUNCTION(BlueprintPure, Category = "GameplayEffect")
	float GetStartWorldTime() const { return StartWorldTime; }

	UFUNCTION(BlueprintPure, Category = "GameplayEffect")
	float GetDuration() const { return Duration; }

private:
	// Effect icon.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTexture2D> Icon;

	// Display name of the effect.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	FText Name;

	// Display description of the effect.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	FText Description;

	// Current number of stacks.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	int32 StackCount = 0;

	// Good/bad/neutral reading; bind row tint to this via the conversion library.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	EGameplayEffectPositiveType PositiveType = EGameplayEffectPositiveType::Neutral;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	float StartWorldTime = 0.f;

	// Duration model cached from the active effect (see InitDuration for encoding).
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Category = "GameplayEffect", meta = (AllowPrivateAccess = "true"))
	float Duration = 0.f;
};
