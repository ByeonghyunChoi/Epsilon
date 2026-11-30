#include "AbilitySystem/Abilities/GA_ComboAttack.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Characters/EpsilonCharacter.h"
#include "Components/EpsilonTargetingComponent.h"
#include "Components/EpsilonWeaponComponent.h"
#include "Components/EpsilonHitDetector.h"
#include "AbilitySystem/FunctionLibrary/EpsilonCombatLibrary.h"
#include "Utilities/EpsilonGameplayTags.h"

UGA_ComboAttack::UGA_ComboAttack()
{
	AbilityTags.AddTag(TAG_Ability_Attack_Combo);
	AbilityTags.AddTag(TAG_State_Attack_Active);
	ActivationOwnedTags.AddTag(TAG_State_Attack_Active);
	ActivationBlockedTags.AddTag(TAG_State_Attack_Active);
	ActivationBlockedTags.AddTag(TAG_State_Hit_Reacting);
}

void UGA_ComboAttack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	UE_LOG(LogTemp, Warning, TEXT("[Player] ActivateAbility called"));

	CurrentComboIndex = 0;
	bNextComboQueued = false;
	CachedActorInfo = ActorInfo;

	if (!ComboData.IsValidIndex(CurrentComboIndex) || !ComboData[CurrentComboIndex].Montage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (AEpsilonCharacter* OwnerChar = Cast<AEpsilonCharacter>(ActorInfo->AvatarActor.Get()))
	{
		OwnerChar->GetEpsilonTargetingComponent()->AcquireNewLock(); // 콤보 시작 시 1회

		if (UEpsilonWeaponComponent* Weapon = OwnerChar->GetWeaponComponent())
		{
			if (UEpsilonHitDetector* Detector = Weapon->GetHitDetector())
			{
				Detector->OnHitDetected.AddDynamic(this, &UGA_ComboAttack::HandleWeaponHit);
			}
		}
	}

	PlayComboMontage(CurrentComboIndex);
}

void UGA_ComboAttack::SetComboWindowOpen(bool bOpen)
{
	bComboWindowOpen = bOpen;

	UE_LOG(LogTemp, Warning, TEXT("ComboWindowOpen changed to: %s"), bOpen ? TEXT("true") : TEXT("false"));
}

void UGA_ComboAttack::RequestNextCombo()
{
	if (bComboWindowOpen)
	{
		bNextComboQueued = true;
		TryAdvanceComboIfQueued(); // 윈도우가 이미 열려있는 중에 입력이 들어온 경우, 바로 전환 시도
	}
	// 윈도우가 닫혀있으면 입력은 그냥 버려짐 (아무것도 안 함)
}

void UGA_ComboAttack::TryAdvanceComboIfQueued()
{
	if (bComboWindowOpen && bNextComboQueued && ComboData.IsValidIndex(CurrentComboIndex + 1))
	{
		CurrentComboIndex++;
		bNextComboQueued = false;
		bComboWindowOpen = false;
		PlayComboMontage(CurrentComboIndex);
	}
}

UGA_ComboAttack* UGA_ComboAttack::FindActiveInstance(AActor* OwnerActor)
{
	if (!OwnerActor) return nullptr;

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(OwnerActor);
	if (!ASI) return nullptr;

	UAbilitySystemComponent* ASC = ASI->GetAbilitySystemComponent();
	if (!ASC) return nullptr;

	for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
	{
		if (Spec.IsActive())
		{
			for (UGameplayAbility* Instance : Spec.GetAbilityInstances())
			{
				if (UGA_ComboAttack* ComboInstance = Cast<UGA_ComboAttack>(Instance))
				{
					return ComboInstance;
				}
			}
		}
	}

	return nullptr;
}

void UGA_ComboAttack::PlayComboMontage(int32 ComboIndex)
{
	if (CurrentMontageTask)
	{
		CurrentMontageTask->OnCompleted.RemoveAll(this);
		CurrentMontageTask->OnInterrupted.RemoveAll(this);
		CurrentMontageTask->OnCancelled.RemoveAll(this);
	}

	if (CachedActorInfo)
	{
		if (AEpsilonCharacter* OwnerChar = Cast<AEpsilonCharacter>(CachedActorInfo->AvatarActor.Get()))
		{
			OwnerChar->GetEpsilonTargetingComponent()->UpdateMotionWarpTarget(
				FName("AttackTarget"), AttackReachDistance, MaxWarpDistance);
		}
	}

	CurrentMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this, FName("PlayComboMontage"),
		ComboData[ComboIndex].Montage,
		1.0f,
		ComboData[ComboIndex].SectionName
	);

	CurrentMontageTask->OnCompleted.AddDynamic(this, &UGA_ComboAttack::OnMontageCompleted);
	CurrentMontageTask->OnInterrupted.AddDynamic(this, &UGA_ComboAttack::OnMontageCompleted);
	CurrentMontageTask->OnCancelled.AddDynamic(this, &UGA_ComboAttack::OnMontageCompleted);
	CurrentMontageTask->ReadyForActivation();

}

void UGA_ComboAttack::HandleWeaponHit(AActor* HitActor)
{
	if (!CachedActorInfo || !HitActor) return;

	AActor* Instigator = CachedActorInfo->AvatarActor.Get();
	UEpsilonCombatLibrary::ApplyDamage(Instigator, HitActor, DamageEffectClass, DamageAmount);
}

void UGA_ComboAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	UE_LOG(LogTemp, Warning, TEXT("[Player] EndAbility called, bWasCancelled=%s"), bWasCancelled ? TEXT("true") : TEXT("false"));

	if (ActorInfo && ActorInfo->AvatarActor.IsValid())
	{
		if (AEpsilonCharacter* OwnerChar = Cast<AEpsilonCharacter>(ActorInfo->AvatarActor.Get()))
		{
			OwnerChar->GetEpsilonTargetingComponent()->ClearLock();

			if (UEpsilonWeaponComponent* Weapon = OwnerChar->GetWeaponComponent())
			{
				if (UEpsilonHitDetector* Detector = Weapon->GetHitDetector())
				{
					Detector->OnHitDetected.RemoveDynamic(this, &UGA_ComboAttack::HandleWeaponHit);
					Detector->EndDetection(); // 혹시 판정 도중이었다면 강제 종료
				}
			}
		}
	}

	CurrentComboIndex = 0;
	bNextComboQueued = false;
	bComboWindowOpen = false;
	CurrentMontageTask = nullptr;

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_ComboAttack::OnMontageCompleted()
{
	UE_LOG(LogTemp, Warning, TEXT("[Player] OnMontageCompleted called"));
	K2_EndAbility();
}