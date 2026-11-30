// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BTDecorator_HasTarget.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_HasTarget::UBTDecorator_HasTarget()
{
	NodeName = "Has Target";
}

bool UBTDecorator_HasTarget::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
	{
		UE_LOG(LogTemp, Warning, TEXT("HasTarget: No Blackboard Component"));
		return false;
	}

	UObject* Value = BB->GetValueAsObject(BlackboardKey.SelectedKeyName);

	//UE_LOG(LogTemp, Warning, TEXT("HasTarget evaluated: Key=%s, Value=%s, Result=%s"),
	//	*BlackboardKey.SelectedKeyName.ToString(),
	//	Value ? *Value->GetName() : TEXT("None"),
	//	Value ? TEXT("true") : TEXT("false"));

	return Value != nullptr;
}
