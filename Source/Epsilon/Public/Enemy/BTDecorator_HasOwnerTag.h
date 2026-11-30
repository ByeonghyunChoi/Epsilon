// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_HasOwnerTag.generated.h"

/**
 * 
 */
UCLASS()
class EPSILON_API UBTDecorator_HasOwnerTag : public UBTDecorator
{
	GENERATED_BODY()
	
public:
	UBTDecorator_HasOwnerTag();

	UPROPERTY(EditAnywhere, Category = "Condition")
	FGameplayTag RequiredTag;

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
