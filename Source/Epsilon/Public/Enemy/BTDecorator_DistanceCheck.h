// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_DistanceCheck.generated.h"

/**
 * 
 */
UCLASS()
class EPSILON_API UBTDecorator_DistanceCheck : public UBTDecorator
{
	GENERATED_BODY()
	
public:
	UBTDecorator_DistanceCheck();

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	struct FBlackboardKeySelector VectorKey; // HomeLocation

	UPROPERTY(EditAnywhere, Category = "Condition")
	float Distance = 400.f;

	// true면 "거리 이상일 때" 통과, false면 "거리 이하일 때" 통과
	UPROPERTY(EditAnywhere, Category = "Condition")
	bool bCheckGreaterThan = true;

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
