// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EpsilonEnemyController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"

AEpsilonEnemyController::AEpsilonEnemyController()
{
	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComponent"));
	SetPerceptionComponent(*AIPerceptionComponent);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 500.f;
	SightConfig->LoseSightRadius = 550.f; // 감지 반경보다 살짝 크게 — 경계선에서 깜빡이는 것 방지
	SightConfig->PeripheralVisionAngleDegrees = 60.f; // 좌우 60도씩, 총 120도
	SightConfig->SetMaxAge(5.f); // 시야에서 벗어나도 5초간은 마지막 위치 기억
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	AIPerceptionComponent->ConfigureSense(*SightConfig);
	AIPerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());

	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AEpsilonEnemyController::OnTargetPerceptionUpdated);
}

void AEpsilonEnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	UE_LOG(LogTemp, Warning, TEXT("OnPossess called. BehaviorTreeAsset: %s"),
		BehaviorTreeAsset ? TEXT("Valid") : TEXT("Null"));

	if (BehaviorTreeAsset)
	{
		const bool bSuccess = RunBehaviorTree(BehaviorTreeAsset);
		UE_LOG(LogTemp, Warning, TEXT("RunBehaviorTree result: %s"), bSuccess ? TEXT("true") : TEXT("false"));

		if (UBlackboardComponent* BB = GetBlackboardComponent())
		{
			BB->SetValueAsVector(FName("HomeLocation"), InPawn->GetActorLocation());
			UE_LOG(LogTemp, Warning, TEXT("BlackboardComponent valid, HomeLocation set"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("BlackboardComponent is NULL"));
		}
	}
}

void AEpsilonEnemyController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	UE_LOG(LogTemp, Warning, TEXT("OnTargetPerceptionUpdated: Actor=%s, Sensed=%s"),
		Actor ? *Actor->GetName() : TEXT("None"),
		Stimulus.WasSuccessfullySensed() ? TEXT("true") : TEXT("false"));

	if (!Actor) return;

	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB) return;

	if (Stimulus.WasSuccessfullySensed())
	{
		BB->SetValueAsObject(FName("TargetActor"), Actor);
		UE_LOG(LogTemp, Warning, TEXT("TargetActor set to %s"), *Actor->GetName());
	}
}
