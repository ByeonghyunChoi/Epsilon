// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EpsilonHitDetector.h"
#include "Kismet/KismetSystemLibrary.h"

UEpsilonHitDetector::UEpsilonHitDetector()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UEpsilonHitDetector::BeginDetection()
{
	bIsDetecting = true;
	HitActorsThisDetection.Empty();
}

void UEpsilonHitDetector::EndDetection()
{
	bIsDetecting = false;
	HitActorsThisDetection.Empty();
}

void UEpsilonHitDetector::DetectSweep(FVector PrevLocation, FVector CurrentLocation, float Radius)
{
	if (!bIsDetecting) return;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return;

	TArray<FHitResult> HitResults;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerActor);
	ActorsToIgnore.Append(HitActorsThisDetection);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	UKismetSystemLibrary::SphereTraceMultiForObjects(
		OwnerActor, PrevLocation, CurrentLocation, Radius,
		ObjectTypes, false, ActorsToIgnore,
		EDrawDebugTrace::None, HitResults, true
	);

	ProcessHitResults(HitResults);
}

void UEpsilonHitDetector::DetectSphere(FVector Center, float Radius)
{
	if (!bIsDetecting) return;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return;

	TArray<FHitResult> HitResults;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerActor);
	ActorsToIgnore.Append(HitActorsThisDetection);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	UKismetSystemLibrary::SphereTraceMultiForObjects(
		OwnerActor, Center, Center, Radius,
		ObjectTypes, false, ActorsToIgnore,
		EDrawDebugTrace::None, HitResults, true
	);

	ProcessHitResults(HitResults);
}

void UEpsilonHitDetector::DetectCone(FVector Origin, FVector ForwardDirection, float Radius, float HalfAngleDegrees)
{
	if (!bIsDetecting) return;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return;

	TArray<FHitResult> RawHitResults;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerActor);
	ActorsToIgnore.Append(HitActorsThisDetection);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	UKismetSystemLibrary::SphereTraceMultiForObjects(
		OwnerActor, Origin, Origin, Radius,
		ObjectTypes, false, ActorsToIgnore,
		EDrawDebugTrace::ForDuration, RawHitResults, true
	);

	const FVector NormalizedForward = ForwardDirection.GetSafeNormal();

	TArray<FHitResult> FilteredResults;
	for (const FHitResult& Hit : RawHitResults)
	{
		AActor* Candidate = Hit.GetActor();
		if (!Candidate) continue;

		const FVector ToCandidate = (Candidate->GetActorLocation() - Origin).GetSafeNormal();
		const float DotProduct = FVector::DotProduct(NormalizedForward, ToCandidate);
		const float AngleDeg = FMath::RadiansToDegrees(FMath::Acos(DotProduct));

		if (AngleDeg <= HalfAngleDegrees)
		{
			FilteredResults.Add(Hit);
		}
	}

	ProcessHitResults(FilteredResults);
}

void UEpsilonHitDetector::ProcessHitResults(const TArray<FHitResult>& HitResults)
{
	AActor* OwnerActor = GetOwner();

	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActor || HitActor == OwnerActor) continue;
		if (HitActorsThisDetection.Contains(HitActor)) continue;

		HitActorsThisDetection.Add(HitActor);
		OnHitDetected.Broadcast(HitActor);
	}
}

