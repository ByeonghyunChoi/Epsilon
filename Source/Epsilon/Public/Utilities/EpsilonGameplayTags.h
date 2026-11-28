#pragma once

#include "NativeGameplayTags.h"

//Ability. - 어빌리티를 식별하는 태그
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Ability_Attack_Combo)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Ability_Attack_Enemy)

//State. - 캐릭터의 현재 상태를 나타내는 태그
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_Attack_Active)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_Attack_Parryable)

//Data. - 수치 전달 용 태그
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Data_Damage)