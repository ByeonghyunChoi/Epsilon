// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BTDecorator_HasOwnerTag.h"
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"

UBTDecorator_HasOwnerTag::UBTDecorator_HasOwnerTag()
{
	NodeName = "Has Owner Tag";
}

bool UBTDecorator_HasOwnerTag::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController || !AIController->GetPawn()) return false;

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(AIController->GetPawn());
	if (!ASI) return false;

	UAbilitySystemComponent* ASC = ASI->GetAbilitySystemComponent();
	if (!ASC) return false;

	return ASC->HasMatchingGameplayTag(RequiredTag);
}
