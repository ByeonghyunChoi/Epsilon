// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BTTask_Attack.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "Utilities/EpsilonGameplayTags.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = "Attack";
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController || !AIController->GetPawn())
	{
		return EBTNodeResult::Failed;
	}

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(AIController->GetPawn());
	if (!ASI) return EBTNodeResult::Failed;

	UAbilitySystemComponent* ASC = ASI->GetAbilitySystemComponent();
	if (!ASC) return EBTNodeResult::Failed;

	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(TAG_Ability_Attack_Enemy);
	ASC->TryActivateAbilitiesByTag(TagContainer);

	return EBTNodeResult::Succeeded;
}
