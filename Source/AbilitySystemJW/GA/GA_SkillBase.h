// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Header/GlobalEnum.h"
#include "GA_SkillBase.generated.h"

/**
 *  만약 여기서 Player관련 기능을 넣게 된다면 CombatMode가 들어가면 PlayerSkillBase로 상속을 내려야할거같다. 
 */
UCLASS()
class ABILITYSYSTEMJW_API UGA_SkillBase : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UGA_SkillBase();

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnCompleteCallback();
	UFUNCTION()
	void OnInterruptedCallback();

	//FName GetNextSection();
	//void StartComboTimer();
	//void CheckComboInput();

#pragma region Montage Propertys

protected:
	UPROPERTY(EditAnywhere, Category = "Montage")
	TMap<ECombatMode,TObjectPtr<UAnimMontage>> m_Montages;

	UPROPERTY(EditAnywhere, Category = "Montage")
	FName m_SectionName;							// 아직은 단일 세션만을 재생하는 형태로 구현.


#pragma endregion


protected:
	FTimerHandle m_SkillTimerHandle;
	uint8 m_HasNextInput : 1;


protected:
	uint8 m_OriginMovementMode;
};
