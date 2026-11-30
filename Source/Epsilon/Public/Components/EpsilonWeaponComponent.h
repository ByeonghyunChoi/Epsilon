// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EpsilonWeaponComponent.generated.h"

class UStaticMeshComponent;
class UEpsilonHitDetector;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class EPSILON_API UEpsilonWeaponComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UEpsilonWeaponComponent();


public:
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FName AttachSocketName = FName("HandGrip_R");

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FVector AttachLocationOffset = FVector::ZeroVector;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FRotator AttachRotationOffset = FRotator::ZeroRotator;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|HitDetection")
	FName WeaponStartSocketName = FName("WeaponStart");

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|HitDetection")
	FName WeaponEndSocketName = FName("WeaponEnd");

public:
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void AttachToOwnerMesh(USkeletalMeshComponent* OwnerMesh);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	UStaticMeshComponent* GetWeaponMesh() const { return WeaponMesh; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	UEpsilonHitDetector* GetHitDetector() const { return HitDetector; }

	UFUNCTION(BlueprintCallable, Category = "Weapon|HitDetection")
	FVector GetWeaponStartLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon|HitDetection")
	FVector GetWeaponEndLocation() const;

	// 판정 시작 시 호출 — HitDetector를 활성화하고 위치 추적을 리셋
	UFUNCTION(BlueprintCallable, Category = "Weapon|HitDetection")
	void StartWeaponTrace();

	// 판정 종료 시 호출
	UFUNCTION(BlueprintCallable, Category = "Weapon|HitDetection")
	void StopWeaponTrace();

	// 매 프레임(Tick)에서 호출 — 소켓 위치를 추적해서 HitDetector에 스윕 요청
	void UpdateWeaponTrace();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UEpsilonHitDetector> HitDetector;

	bool bHasPreviousFrameLocations = false;
	FVector PreviousStartLocation;
	FVector PreviousEndLocation;
};
