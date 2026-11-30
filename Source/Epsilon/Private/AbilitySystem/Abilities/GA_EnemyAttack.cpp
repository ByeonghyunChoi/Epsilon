// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_EnemyAttack.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystem/FunctionLibrary/EpsilonCombatLibrary.h"
#include "Components/EpsilonHitDetector.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Utilities/EpsilonGameplayTags.h"

UGA_EnemyAttack::UGA_EnemyAttack()
{
	AbilityTags.AddTag(TAG_Ability_Attack_Enemy);
	AbilityTags.AddTag(TAG_State_Attack_Active);
	ActivationOwnedTags.AddTag(TAG_State_Attack_Active);
	ActivationBlockedTags.AddTag(TAG_State_Attack_Active);
	ActivationBlockedTags.AddTag(TAG_State_Hit_Reacting);
}

void UGA_EnemyAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	CachedActorInfo = ActorInfo;

	if (!AttackMontage || !ActorInfo || !ActorInfo->AvatarActor.IsValid())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	AActor* OwnerActor = ActorInfo->AvatarActor.Get();

	if (UEpsilonHitDetector* Detector = OwnerActor->FindComponentByClass<UEpsilonHitDetector>())
	{
		Detector->OnHitDetected.AddDynamic(this, &UGA_EnemyAttack::HandleEnemyWeaponHit);
	}


	UAbilityTask_PlayMontageAndWait* Task =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, FName("PlayEnemyAttackMontage"), AttackMontage);

	Task->OnCompleted.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->OnInterrupted.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->OnCancelled.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->ReadyForActivation();
}

void UGA_EnemyAttack::PerformHitCheck()
{
	if (!CachedActorInfo || !CachedActorInfo->AvatarActor.IsValid()) return;

	AActor* OwnerActor = CachedActorInfo->AvatarActor.Get();

	UEpsilonHitDetector* Detector = OwnerActor->FindComponentByClass<UEpsilonHitDetector>();
	if (!Detector) return;

	// 단발 판정 — 시작하고 바로 한 번 검사 후 끝냄
	Detector->BeginDetection();
	Detector->DetectCone(OwnerActor->GetActorLocation(), OwnerActor->GetActorForwardVector(), HitCheckRange, HitCheckHalfAngle);
	Detector->EndDetection();
}

void UGA_EnemyAttack::HandleEnemyWeaponHit(AActor* HitActor)
{
	UE_LOG(LogTemp, Warning, TEXT("Enemy hit: %s"), *HitActor->GetName());

	if (!CachedActorInfo || !HitActor) return;

	AActor* Instigator = CachedActorInfo->AvatarActor.Get();
	UEpsilonCombatLibrary::ApplyDamage(Instigator, HitActor, DamageEffectClass, DamageAmount);
}

void UGA_EnemyAttack::OnMontageCompleted()
{
	K2_EndAbility();
}

void UGA_EnemyAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ActorInfo && ActorInfo->AvatarActor.IsValid())
	{
		if (UEpsilonHitDetector* Detector = ActorInfo->AvatarActor->FindComponentByClass<UEpsilonHitDetector>())
		{
			Detector->OnHitDetected.RemoveDynamic(this, &UGA_EnemyAttack::HandleEnemyWeaponHit);
			Detector->EndDetection(); // 혹시 판정 중이었다면 강제로 끔
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
