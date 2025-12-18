// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_HitCheck.generated.h"

class ATA_Trace;
/**
 * 블루프린트로 GameplayEffect랑 GameplayCue를 세팅해주도록하자.
 */
UCLASS()
class ABILITYSYSTEMJW_API UGA_HitCheck : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UGA_HitCheck();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:

	UFUNCTION(BlueprintNativeEvent)
	void OnTraceResultCallback(const FGameplayAbilityTargetDataHandle& TargetDataHandle);
	virtual void OnTraceResultCallback_Implementation(const FGameplayAbilityTargetDataHandle& TargetDataHandle);


	float m_CurrentNumber;

	UPROPERTY(EditAnywhere, Category = "GAS")
	TSubclassOf<ATA_Trace> m_TargetActorClass;
};
