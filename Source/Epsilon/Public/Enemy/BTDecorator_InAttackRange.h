// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_InAttackRange.generated.h"

/**
 * 
 */
UCLASS()
class EPSILON_API UBTDecorator_InAttackRange : public UBTDecorator
{
	GENERATED_BODY()
	
public:
	UBTDecorator_InAttackRange();

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	struct FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Condition")
	float AttackRange = 150.f;

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
