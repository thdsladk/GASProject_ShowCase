// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "GEExecCalc_Damage.generated.h"

/**
 * 데미지 계산: Final = 기본공격(AttackRate 계열 캡처) × 공격타입 계수(UGE_AttackDamage 에셋에 정의)
 * 특수 계산이 필요한 GE는 BP 서브클래스에서 Execute(BlueprintNativeEvent)를 재정의해 대체 가능.
 */
UCLASS()
class ABILITYSYSTEMJW_API UGEExecCalc_Damage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
public:
	UGEExecCalc_Damage();

	virtual void Execute_Implementation(
		const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;
};
