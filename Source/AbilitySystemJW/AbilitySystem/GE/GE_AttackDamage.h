// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "ScalableFloat.h"
#include "Header/GlobalEnum.h"
#include "GE_AttackDamage.generated.h"

/**
 * 공격 타입별 데미지 GE의 공통 부모.
 * BP 자식(BPGE_Damage_LightHit 등)이 계수/기본 어트리뷰트만 설정하면 되도록
 * Instant + GEExecCalc_Damage 장착은 생성자에서 고정한다.
 */
UCLASS()
class ABILITYSYSTEMJW_API UGE_AttackDamage : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_AttackDamage();

	float GetDamageCoefficient(float InLevel) const { return m_DamageCoefficient.GetValueAtLevel(InLevel); }
	EAttributeType GetBaseAttributeType() const { return m_BaseAttributeType; }

protected:
	// 공격 타입별 배율 (CurveTable 연결 시 레벨 스케일링 지원)
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	FScalableFloat m_DamageCoefficient = FScalableFloat(1.0f);

	// 기본 데미지로 캡처할 어트리뷰트 종류 (Character=AttackRate, CharacterSkill=SkillAttackRate)
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	EAttributeType m_BaseAttributeType = EAttributeType::CharacterAttribute;
};
