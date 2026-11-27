// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/GA_EnemyAttack.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystem/FunctionLibrary/EpsilonCombatLibrary.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UGA_EnemyAttack::UGA_EnemyAttack()
{
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Attack.Enemy")));
	ActivationOwnedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Attack.Active")));
	ActivationBlockedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Attack.Active")));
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

	UAbilityTask_PlayMontageAndWait* Task =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, FName("PlayEnemyAttackMontage"), AttackMontage);

	Task->OnCompleted.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->OnInterrupted.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->OnCancelled.AddDynamic(this, &UGA_EnemyAttack::OnMontageCompleted);
	Task->ReadyForActivation();
}

void UGA_EnemyAttack::TryApplyDamageToTarget()
{
	if (!CachedActorInfo || !CachedActorInfo->AvatarActor.IsValid()) return;

	AActor* OwnerActor = CachedActorInfo->AvatarActor.Get();

	// AIController의 Blackboard에서 TargetActor를 가져옴
	APawn* OwnerPawn = Cast<APawn>(OwnerActor);
	if (!OwnerPawn) return;

	AAIController* AIController = Cast<AAIController>(OwnerPawn->GetController());
	if (!AIController) return;

	UBlackboardComponent* BB = AIController->GetBlackboardComponent();
	if (!BB) return;

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(FName("TargetActor")));
	if (!TargetActor) return;

	const float Distance = FVector::Dist(OwnerActor->GetActorLocation(), TargetActor->GetActorLocation());
	if (Distance > HitCheckRange) return; // 그 사이 타겟이 도망갔으면 공격 무효

	UEpsilonCombatLibrary::ApplyDamage(OwnerActor, TargetActor, DamageEffectClass, DamageAmount);
}

void UGA_EnemyAttack::OnMontageCompleted()
{
	K2_EndAbility();
}
