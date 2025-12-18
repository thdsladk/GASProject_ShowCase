// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_HitCheck.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GA/Task/AT_Trace.h"
#include "GA/TargetActor/TA_Trace.h"
#include "Attribute/CharacterAttributeSet.h"
#include "Tag/JWGameplayTag.h"

#include "AbilitySystemJW.h"

UGA_HitCheck::UGA_HitCheck()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_HitCheck::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	m_CurrentNumber = TriggerEventData->EventMagnitude;

	UAT_Trace* AttackTraceTask = UAT_Trace::CreateTask(this, m_TargetActorClass);
	AttackTraceTask->OnComplete.AddDynamic(this, &UGA_HitCheck::OnTraceResultCallback);
	AttackTraceTask->ReadyForActivation();
}

void UGA_HitCheck::OnTraceResultCallback_Implementation(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	/*
	if (UAbilitySystemBlueprintLibrary::TargetDataHasHitResult(TargetDataHandle, 0))
	{
		// HitResult가 있는 데이터

		FHitResult HitResult = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0);
		JWGAS_LOG(LogJWGAS, Log, TEXT("Target %s Detected"), *(HitResult.GetActor()->GetName()));

		UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitResult.GetActor());
		if (SourceASC == nullptr || TargetASC == nullptr)
		{
			JWGAS_LOG(LogJWGAS, Error, TEXT("ASC not found!"));
			return;
		}

		const UCharacterAttributeSet* SourceAttribute = SourceASC->GetSet<UCharacterAttributeSet>();
		if (SourceAttribute == nullptr)
		{
			JWGAS_LOG(LogJWGAS, Error, TEXT("Attribute not found!"));
			return;
		}

		// Damage Effect Part
		//FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackDamageEffect, m_CurrentLevel);
		//if (EffectSpecHandle.IsValid())
		//{
		//	ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, EffectSpecHandle, TargetDataHandle);
		//
		//	FGameplayEffectContextHandle CueContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(EffectSpecHandle);
		//	CueContextHandle.AddHitResult(HitResult);
		//	FGameplayCueParameters CueParam;
		//	CueParam.EffectContext = CueContextHandle;
		//
		//	TargetASC->ExecuteGameplayCue(JWTAG_GAMEPLAYCUE_CHARACTER_ATTACKHIT, CueParam);
		//}


		//// Buff 적용  [ 콤보 데미지 증가용 ]
		//FGameplayEffectSpecHandle BuffEffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackBuffEffect);
		//if (BuffEffectSpecHandle.IsValid())
		//{
		//	ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffEffectSpecHandle);
		//}
	}
	else if (UAbilitySystemBlueprintLibrary::TargetDataHasActor(TargetDataHandle, 0))
	{
		// HitResult가 없는 데이터

		UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();

		//FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackDamageEffect, m_CurrentLevel);
		//if (EffectSpecHandle.IsValid())
		//{
		//	ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, EffectSpecHandle, TargetDataHandle);
		//
		//	FGameplayEffectContextHandle CueContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(EffectSpecHandle);
		//	CueContextHandle.AddActors(TargetDataHandle.Data[0].Get()->GetActors(), false);
		//	FGameplayCueParameters CueParam;
		//	CueParam.EffectContext = CueContextHandle;
		//
		//	SourceASC->ExecuteGameplayCue(JWTAG_GAMEPLAYCUE_CHARACTER_ATTACKHIT, CueParam);
		//}
	}


	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
	*/
}

