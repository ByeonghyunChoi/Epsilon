// Fill out your copyright notice in the Description page of Project Settings.


#include "Utilities/EpsilonGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Ability_Attack_Combo, "Ability.Attack.Combo", "플레이어 콤보 공격 어빌리티 식별 태그")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Ability_Attack_Enemy, "Ability.Attack.Enemy", "몬스터 공격 어빌리티 식별 태그")

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_State_Attack_Active, "State.Attack.Active", "공격 모션 진행 중 상태 (플레이어/몬스터 공유, 추후 분리 검토)")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_State_Attack_Parryable, "State.Attack.Parryable", "적 공격의 패링 가능 구간")

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_Data_Damage, "Data.Damage", "GameplayEffect SetByCaller 데미지 값 전달용")