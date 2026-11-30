// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EpsilonWeaponComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/EpsilonHitDetector.h"

UEpsilonWeaponComponent::UEpsilonWeaponComponent()
{
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	HitDetector = CreateDefaultSubobject<UEpsilonHitDetector>(TEXT("HitDetector"));
}

void UEpsilonWeaponComponent::AttachToOwnerMesh(USkeletalMeshComponent* OwnerMesh)
{
	if (!OwnerMesh || !WeaponMesh) return;

	WeaponMesh->AttachToComponent(OwnerMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttachSocketName);
	WeaponMesh->SetRelativeLocation(AttachLocationOffset);
	WeaponMesh->SetRelativeRotation(AttachRotationOffset);
}

FVector UEpsilonWeaponComponent::GetWeaponStartLocation() const
{
	if (!WeaponMesh) return FVector::ZeroVector;

	return WeaponMesh->DoesSocketExist(WeaponStartSocketName)
		? WeaponMesh->GetSocketLocation(WeaponStartSocketName)
		: WeaponMesh->GetComponentLocation();
}

FVector UEpsilonWeaponComponent::GetWeaponEndLocation() const
{
	if (!WeaponMesh) return FVector::ZeroVector;
	return WeaponMesh->DoesSocketExist(WeaponEndSocketName)
		? WeaponMesh->GetSocketLocation(WeaponEndSocketName)
		: WeaponMesh->GetComponentLocation();
}

void UEpsilonWeaponComponent::StartWeaponTrace()
{
	if (HitDetector)
	{
		HitDetector->BeginDetection();
	}
	bHasPreviousFrameLocations = false; // 이번 공격의 위치 추적을 새로 시작
}

void UEpsilonWeaponComponent::StopWeaponTrace()
{
	if (HitDetector)
	{
		HitDetector->EndDetection();
	}
	bHasPreviousFrameLocations = false;
}

void UEpsilonWeaponComponent::UpdateWeaponTrace()
{
	if (!HitDetector || !HitDetector->IsDetecting()) return;

	const FVector CurrentStart = GetWeaponStartLocation();
	const FVector CurrentEnd = GetWeaponEndLocation();

	if (bHasPreviousFrameLocations)
	{
		HitDetector->DetectSweep(PreviousStartLocation, CurrentStart, 10.f);
		HitDetector->DetectSweep(PreviousEndLocation, CurrentEnd, 10.f);
	}

	PreviousStartLocation = CurrentStart;
	PreviousEndLocation = CurrentEnd;
	bHasPreviousFrameLocations = true;
}


