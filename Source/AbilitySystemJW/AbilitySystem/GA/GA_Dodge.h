// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GA/GA_AbilityBase.h"
#include "GA_Dodge.generated.h"

/**
 * 
 */
UCLASS()
class ABILITYSYSTEMJW_API UGA_Dodge : public UGA_AbilityBase
{
	GENERATED_BODY()
public:
	UGA_Dodge();

public:
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnCompleteCallback();

	UFUNCTION()
	void OnInterruptedCallback();

protected:
	FName GetDodgeSectionName();

private:
	void ComputeMotionWarping(AActor* Actor);

protected:
	UPROPERTY(EditAnywhere, Category = "Cost")
	float m_Cost;
	UPROPERTY(EditAnywhere, Category = "SkillAttribute")
	double m_Distance;
	UPROPERTY(EditAnywhere, Category = "SkillAttribute")
	float m_RatioSpeed;

	TWeakObjectPtr<UAnimMontage> m_CurrentMontage;

};
