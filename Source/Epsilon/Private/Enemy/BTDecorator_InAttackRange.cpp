// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BTDecorator_InAttackRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"

UBTDecorator_InAttackRange::UBTDecorator_InAttackRange()
{
	NodeName = "In Attack Range";
}

bool UBTDecorator_InAttackRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return false;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController || !AIController->GetPawn()) return false;

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("InAttackRange: No TargetActor"));
		return false;
	}

	const float CurrentDistance = FVector::Dist(AIController->GetPawn()->GetActorLocation(), TargetActor->GetActorLocation());
	const bool bInRange = CurrentDistance <= AttackRange;

	//UE_LOG(LogTemp, Warning, TEXT("InAttackRange evaluated: Distance=%f, Range=%f, Result=%s"),
	//	CurrentDistance, AttackRange, bInRange ? TEXT("true") : TEXT("false"));

	return bInRange;
}
