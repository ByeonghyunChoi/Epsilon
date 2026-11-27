// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Notifies/AnimNotify_EnemyHit.h"
#include "Components/SkeletalMeshComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystem/Abilities/GA_EnemyAttack.h"


void UAnimNotify_EnemyHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp) return;

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(MeshComp->GetOwner());
	if (!ASI) return;

	UAbilitySystemComponent* ASC = ASI->GetAbilitySystemComponent();
	if (!ASC) return;

	for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
	{
		if (Spec.IsActive())
		{
			for (UGameplayAbility* Instance : Spec.GetAbilityInstances())
			{
				if (UGA_EnemyAttack* AttackInstance = Cast<UGA_EnemyAttack>(Instance))
				{
					AttackInstance->TryApplyDamageToTarget();
				}
			}
		}
	}
}