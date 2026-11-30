// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_HitReaction.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Utilities/EpsilonGameplayTags.h"

UGA_HitReaction::UGA_HitReaction()
{
	AbilityTags.AddTag(TAG_Ability_HitReaction);
	ActivationOwnedTags.AddTag(TAG_State_Hit_Reacting);

	// 공격 중이든 아니든 피격 리액션은 끼어들 수 있어야 하므로 ActivationBlockedTags는 두지 않음
	CancelAbilitiesWithTag.AddTag(TAG_State_Attack_Active);

	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = TAG_Event_Hit_Received;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);
}

void UGA_HitReaction::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	UE_LOG(LogTemp, Warning, TEXT("[HitReaction] ActivateAbility called"));

	if (!HitReactionMontage || !ActorInfo || !ActorInfo->AvatarActor.IsValid())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_PlayMontageAndWait* Task =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, FName("PlayHitReactionMontage"), HitReactionMontage);

	Task->OnCompleted.AddDynamic(this, &UGA_HitReaction::OnMontageCompleted);
	Task->OnInterrupted.AddDynamic(this, &UGA_HitReaction::OnMontageCompleted);
	Task->OnCancelled.AddDynamic(this, &UGA_HitReaction::OnMontageCompleted);
	Task->ReadyForActivation();
}

void UGA_HitReaction::OnMontageCompleted()
{
	K2_EndAbility();
}