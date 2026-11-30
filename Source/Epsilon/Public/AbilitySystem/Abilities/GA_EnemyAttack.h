// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_EnemyAttack.generated.h"

/**
 * 
 */
UCLASS()
class EPSILON_API UGA_EnemyAttack : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_EnemyAttack();

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<class UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float DamageAmount = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float HitCheckRange = 160.f; // 공격 사거리(150)보다 살짝 여유 있게

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	// 몽타주의 Hit Notify가 호출
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformHitCheck();

protected:
	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;

	float HitCheckHalfAngle = 50.f; // 공격 판정 각도

	UFUNCTION()
	void HandleEnemyWeaponHit(AActor* HitActor);

	UFUNCTION()
	void OnMontageCompleted();

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

};
