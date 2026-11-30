// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EpsilonHitDetector.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitDetected, AActor*, HitActor);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class EPSILON_API UEpsilonHitDetector : public UActorComponent
{
	GENERATED_BODY()

public:
	UEpsilonHitDetector();

	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FOnHitDetected OnHitDetected;

	// 공격 시작 시 호출 — 중복 방지 목록 초기화
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void BeginDetection();

	// 공격 종료 시 호출 — 판정 비활성화
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void EndDetection();

	// 소켓 스윕 판정 (무기 궤적 등 — 이전 프레임과 현재 프레임 두 지점을 스윕)
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DetectSweep(FVector PrevLocation, FVector CurrentLocation, float Radius);

	// 고정 구 범위 판정 (전방위, 장판 등)
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DetectSphere(FVector Center, float Radius);

	// 방향성 있는 콘(부채꼴) 범위 판정 — 근접 공격 등
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DetectCone(FVector Origin, FVector ForwardDirection, float Radius, float HalfAngleDegrees);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsDetecting() const { return bIsDetecting; }

protected:
	bool bIsDetecting = false;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> HitActorsThisDetection;

	void ProcessHitResults(const TArray<FHitResult>& HitResults);
};
