// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BTDecorator_DistanceCheck.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"

UBTDecorator_DistanceCheck::UBTDecorator_DistanceCheck()
{
	NodeName = "Distance Check";
}

bool UBTDecorator_DistanceCheck::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return false;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController || !AIController->GetPawn()) return false;

	const FVector HomeLocation = BB->GetValueAsVector(VectorKey.SelectedKeyName);
	const FVector CurrentLocation = AIController->GetPawn()->GetActorLocation();
	const float CurrentDistance = FVector::Dist(HomeLocation, CurrentLocation);

	return bCheckGreaterThan ? (CurrentDistance > Distance) : (CurrentDistance <= Distance);
}
