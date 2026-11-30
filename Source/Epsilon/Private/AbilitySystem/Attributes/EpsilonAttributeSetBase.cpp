// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Attributes/EpsilonAttributeSetBase.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Utilities/EpsilonGameplayTags.h"

UEpsilonAttributeSetBase::UEpsilonAttributeSetBase()
{
	Health.SetBaseValue(100.f);
	Health.SetCurrentValue(100.f);
	MaxHealth.SetBaseValue(100.f);
	MaxHealth.SetCurrentValue(100.f);
	Damage.SetBaseValue(0.f);
	Damage.SetCurrentValue(0.f);
}

void UEpsilonAttributeSetBase::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
}

void UEpsilonAttributeSetBase::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// Damage 외의 Attribute 변경(MaxHealth 등)은 이 흐름과 무관
	if (Data.EvaluatedData.Attribute != GetDamageAttribute())
	{
		return;
	}

	AActor* OwnerActor = Data.Target.GetAvatarActor();
	if (!OwnerActor) return;

	float LocalDamage = GetDamage();

	// Damage는 휘발성 Meta Attribute이므로 즉시 리셋
	SetDamage(0.f);

	UE_LOG(LogTemp, Warning, TEXT("PostGameplayEffectExecute: LocalDamage=%f"), LocalDamage);

	if (LocalDamage <= 0.f)
	{
		return;
	}

	const float NewHealth = FMath::Clamp(GetHealth() - LocalDamage, 0.f, GetMaxHealth());
	SetHealth(NewHealth);

	UE_LOG(LogTemp, Warning, TEXT("Health updated: %f, sending Event.Hit.Received to %s"), NewHealth, *OwnerActor->GetName());

	FGameplayEventData EventData;
	EventData.Instigator = Data.EffectSpec.GetEffectContext().GetInstigator();
	EventData.Target = OwnerActor;
	EventData.EventMagnitude = LocalDamage;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, TAG_Event_Hit_Received, EventData);
}
