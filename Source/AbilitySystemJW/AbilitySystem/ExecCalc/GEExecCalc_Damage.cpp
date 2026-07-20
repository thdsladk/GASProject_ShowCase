// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/ExecCalc/GEExecCalc_Damage.h"
#include "AbilitySystem/Attribute/CharacterAttributeSet.h"
#include "AbilitySystem/Attribute/CharacterSkillAttributeSet.h"
#include "AbilitySystem/GE/GE_AttackDamage.h"

// 캡처 정의는 프로세스당 1회만 조립해 재사용 (ActionRPG DamageStatics 패턴)
// DECLARE/DEFINE_ATTRIBUTE_CAPTUREDEF 매크로는 protected 멤버에 접근 못하므로 public 정적 게터로 조립
struct FJWDamageStatics
{
	FGameplayEffectAttributeCaptureDefinition AttackRateDef;
	FGameplayEffectAttributeCaptureDefinition SkillAttackRateDef;

	FJWDamageStatics()
		// 공격측 스탯은 스펙 생성(발사) 시점 값으로 동결(bSnapshot=true)
		: AttackRateDef(UCharacterAttributeSet::GetAttackRateAttribute(), EGameplayEffectAttributeCaptureSource::Source, true)
		, SkillAttackRateDef(UCharacterSkillAttributeSet::GetSkillAttackRateAttribute(), EGameplayEffectAttributeCaptureSource::Source, true)
		// 방어 스탯 도입 시: DefenseRateDef(..., Target, false) 추가
	{
	}
};

static const FJWDamageStatics& DamageStatics()
{
	static FJWDamageStatics Statics;
	return Statics;
}

UGEExecCalc_Damage::UGEExecCalc_Damage()
{
	RelevantAttributesToCapture.Add(DamageStatics().AttackRateDef);
	RelevantAttributesToCapture.Add(DamageStatics().SkillAttackRateDef);
}

void UGEExecCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	FAggregatorEvaluateParameters EvalParams;
	EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	// ① 기본 공격값: GE가 지정한 어트리뷰트 종류를 우선 캡처, 실패 시 1.0
	const UGE_AttackDamage* DamageGE = Cast<UGE_AttackDamage>(Spec.Def);
	const EAttributeType BaseAttributeType = (DamageGE != nullptr) ? DamageGE->GetBaseAttributeType() : EAttributeType::CharacterAttribute;

	float AttackValue = 1.0f;
	float CapturedValue = 0.f;
	switch (BaseAttributeType)
	{
		case EAttributeType::CharacterSkillAttribute:
		{
			if (ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().SkillAttackRateDef, EvalParams, CapturedValue))
			{
				AttackValue = CapturedValue;
			}
			break;
		}
		case EAttributeType::CharacterAttribute:
		default:
		{
			if (ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DamageStatics().AttackRateDef, EvalParams, CapturedValue))
			{
				AttackValue = CapturedValue;
			}
			break;
		}
	}

	// ② 공격 타입 계수: GE 에셋(UGE_AttackDamage 서브클래스)에 정의된 값 (레벨 커브 지원)
	const float Coefficient = (DamageGE != nullptr) ? DamageGE->GetDamageCoefficient(Spec.GetLevel()) : 1.0f;

	const float FinalDamage = FMath::Max(AttackValue * Coefficient, 0.f);

	// ③ Damage 메타 어트리뷰트로 출력 → CharacterAttributeSet::PostGameplayEffectExecute에서 체력 정산
	OutExecutionOutput.AddOutputModifier(
		FGameplayModifierEvaluatedData(
			UCharacterAttributeSet::GetDamageAttribute(),
			EGameplayModOp::Additive,
			FinalDamage));
}
