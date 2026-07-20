// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_AttackHitCheck.h"
#include "AbilitySystemJW.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilityTask/AT_Trace.h"
#include "AbilitySystem/TargetActor/TA_Base.h"
#include "Header/JWGameplayTag.h"
#include "Blueprint/UserWidget.h"
#include "UI/DamageFontWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Character/CharacterBase.h"
//#include "GA_SkillHitCheck.h"

//#include "Attribute/CharacterAttributeSet.h"

UGA_AttackHitCheck::UGA_AttackHitCheck()
	:m_CurrentLevel(1.0f)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	m_DamageBuffEffects.Add(JWTAG_EVENT_CHARACTER_LIGTHHIT, nullptr);
	m_GameplayCues_Effect.Add(JWTAG_EVENT_CHARACTER_LIGTHHIT, FGameplayTag::EmptyTag);
	m_GameplayCues_Sound.Add(JWTAG_EVENT_CHARACTER_LIGTHHIT, FGameplayTag::EmptyTag);


}

void UGA_AttackHitCheck::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	JWGAS_LOG(LogJWGAS, Log, TEXT("%s"), *TriggerEventData->EventTag.GetTagName().ToString());

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	m_CurrentLevel = TriggerEventData->EventMagnitude;
	// ���� ������ �±׵��� ��ü�ϱ� ���ؼ� �߰��� �ƴ϶� �����Ѵ�. 
	m_ReceivedTags = TriggerEventData->TargetTags;

	ApplyAbilityTask();
}

void UGA_AttackHitCheck::OnTraceResultCallback(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	if (SourceASC == nullptr) return;

	const FGameplayTag InflictedStatusTag = m_ReceivedTags.GetByIndex(uint8(AnimNotify_GASAttackHitCheck::ETargetTagsOrder::InflictedStatus));

	// HitResult�� �ִ� ��� ( ���� ��ǥ �ǰ� )
	if (UAbilitySystemBlueprintLibrary::TargetDataHasHitResult(TargetDataHandle, 0))
	{
		FHitResult HitResult = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0);
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitResult.GetActor());
		if (TargetASC == nullptr) return;
	
		//Damage Effect ���� 
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(m_DamageEffect, m_CurrentLevel);
		if (SpecHandle.IsValid())
		{
			ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle, TargetDataHandle);
		}


		// Damage Buff Effects ����
		FGameplayEffectContextHandle ContextHandle;
		if (m_DamageBuffEffects.Contains(InflictedStatusTag) == true)
		{
			FGameplayEffectSpecHandle BuffSpecHandle = MakeOutgoingGameplayEffectSpec(*(m_DamageBuffEffects.Find(InflictedStatusTag)), m_CurrentLevel);
			if (BuffSpecHandle.IsValid())
			{
				const TArray<FActiveGameplayEffectHandle> ActiveEffectHandles = ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffSpecHandle, TargetDataHandle);
				if (ActiveEffectHandles.IsEmpty() == false)
				{
		
					// GameplayEvent  HitReact ���� 
					FGameplayEventData PayloadData;
					PayloadData.EventMagnitude = m_CurrentLevel;
					PayloadData.Instigator = SourceASC->GetAvatarActor();
					PayloadData.TargetTags = m_ReceivedTags; // ���� �±� ����
					UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitResult.GetActor(), JWTAG_SHARED_EVENT_HITREACT, PayloadData);
				}


				// Cue ����		// ���⿡ �ִ� ť�� �����÷��� ����Ʈ�� ���������� ����Ǵ� ť.		// ����Ʈ�� ���� ���η� ����Ǵ� ť�� ����Ʈ �ȿ��� �������ְ� �ִ�. 
				ContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(BuffSpecHandle);
				ContextHandle.AddHitResult(HitResult);
				ContextHandle.AddActors(TargetDataHandle.Data[0].Get()->GetActors(), false);
				ContextHandle.AddInstigator(SourceASC->GetAvatarActor(), SourceASC->GetAvatarActor());
				BuffSpecHandle.Data->SetContext(ContextHandle);

				if (m_GameplayCues_Effect.Contains(InflictedStatusTag) == true)
				{
					TargetASC->ExecuteGameplayCue(*m_GameplayCues_Effect.Find(InflictedStatusTag), FGameplayCueParameters(ContextHandle));
				}
				if (m_GameplayCues_Sound.Contains(InflictedStatusTag) == true)
				{
					SourceASC->ExecuteGameplayCue(*m_GameplayCues_Sound.Find(InflictedStatusTag), FGameplayCueParameters(ContextHandle));
				}
			}
		}
		
		// Buff Effects ����
		for (auto& BuffClass : m_BuffEffects)
		{
			FGameplayEffectSpecHandle BuffSpecHandle = MakeOutgoingGameplayEffectSpec(BuffClass, m_CurrentLevel);
			if (BuffSpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffSpecHandle);
			}
		}
	}
	// Actor�� �ִ� ��� ( ���� ��ǥ �ǰ� ) 
	else if (UAbilitySystemBlueprintLibrary::TargetDataHasActor(TargetDataHandle, 0))
	{
		//Damage Effect ���� 
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(m_DamageEffect, m_CurrentLevel);
		if (SpecHandle.IsValid())
		{
			ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle, TargetDataHandle);
		}

		if (m_DamageBuffEffects.Contains(InflictedStatusTag) == true)
		{
			FGameplayEffectSpecHandle BuffSpecHandle = MakeOutgoingGameplayEffectSpec(*(m_DamageBuffEffects.Find(InflictedStatusTag)), m_CurrentLevel);
			if (BuffSpecHandle.IsValid())
			{
				const TArray<FActiveGameplayEffectHandle> ActiveEffectHandles = ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffSpecHandle, TargetDataHandle);
				if (ActiveEffectHandles.IsEmpty() == false)
				{
					for (auto& Actor : TargetDataHandle.Data[0].Get()->GetActors())
					{
						// GameplayEvent  HitReact ���� 
						FGameplayEventData PayloadData;
						PayloadData.EventMagnitude = m_CurrentLevel;
						PayloadData.Instigator = SourceASC->GetAvatarActor();
						PayloadData.TargetTags = m_ReceivedTags; // ���� �±� ����
						UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Actor.Get(), JWTAG_SHARED_EVENT_HITREACT, PayloadData);
					}
				}

				FGameplayEffectContextHandle ContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(BuffSpecHandle);
				ContextHandle.AddActors(TargetDataHandle.Data[0].Get()->GetActors(), false);
				ContextHandle.AddInstigator(SourceASC->GetAvatarActor(), SourceASC->GetAvatarActor());
				BuffSpecHandle.Data->SetContext(ContextHandle);

				if (m_GameplayCues_Effect.Contains(InflictedStatusTag) == true)
				{
					SourceASC->ExecuteGameplayCue(*m_GameplayCues_Effect.Find(InflictedStatusTag), FGameplayCueParameters(ContextHandle));
				}
				if (m_GameplayCues_Sound.Contains(InflictedStatusTag) == true)
				{
					SourceASC->ExecuteGameplayCue(*m_GameplayCues_Sound.Find(InflictedStatusTag), FGameplayCueParameters(ContextHandle));
				}
			}
		}
		
		// Buff Effects ����
		//for (auto& BuffClass : m_BuffEffects)
		//{
		//	FGameplayEffectSpecHandle BuffSpecHandle = MakeOutgoingGameplayEffectSpec(BuffClass, m_CurrentLevel);
		//	if (BuffSpecHandle.IsValid())
		//	{
		//		ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffSpecHandle);
		//	}
		//}
	}
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);

}


void UGA_AttackHitCheck::ApplyAbilityTask()
{
	// Ÿ���� ���������� CreateTask ����° ���ڷ� �Ѱ��ش�. 
	
	UAT_Trace* AttackTraceTask = UAT_Trace::CreateTask(this, m_TargetActorClass);
	AttackTraceTask->OnComplete.AddDynamic(this, &UGA_AttackHitCheck::OnTraceResultCallback);
	AttackTraceTask->ReadyForActivation();
}


#pragma region HitCheckBase Functions

#include "AbilitySystem/AbilityTask/AT_WeaponCollision.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"


UGA_HitCheckBase::UGA_HitCheckBase() :
	m_CurrentLevel(1.0f)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_HitCheckBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (TriggerEventData == nullptr)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	m_CurrentLevel = TriggerEventData->EventMagnitude;
	m_ReceivedTags = TriggerEventData->TargetTags;

	if (m_Mode == EHitCheckMode::Continuous)
	{
		UAT_WeaponCollision* Task = UAT_WeaponCollision::CreateTask(this, m_TargetActorClass);
		m_WeaponCollisionTask = Task;
		Task->OnSendTargetData.AddDynamic(this, &UGA_HitCheckBase::OnTargetDataReceived);
		Task->OnComplete.AddDynamic(this, &UGA_HitCheckBase::OnCollisionTaskComplete);
		Task->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, m_EndTag);
		WaitEndTask->EventReceived.AddDynamic(Task, &UAT_WeaponCollision::FinishWeaponTask);
		WaitEndTask->ReadyForActivation();
	}
	else // Instant
	{
		UAT_Trace* Task = UAT_Trace::CreateTask(this, m_TargetActorClass);
		Task->OnComplete.AddDynamic(this, &UGA_HitCheckBase::OnTargetDataReceived);
		Task->ReadyForActivation();
	}
}

void UGA_HitCheckBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_HitCheckBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_HitCheckBase::OnTargetDataReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (TargetDataHandle.Num() <= 0)
	{
		if (m_Mode == EHitCheckMode::Instant)
		{
			EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		}
		return;
	}

	if (UAbilitySystemBlueprintLibrary::TargetDataHasHitResult(TargetDataHandle, 0))
	{
		const FHitResult HitResult = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0);
		ProcessTargetEntry(HitResult.GetActor(), &HitResult);
	}
	else if (UAbilitySystemBlueprintLibrary::TargetDataHasActor(TargetDataHandle, 0))
	{
		for (const TWeakObjectPtr<AActor>& WeakActor : TargetDataHandle.Data[0].Get()->GetActors())
		{
			ProcessTargetEntry(WeakActor.Get(), nullptr);
		}
	}

	if (m_Mode == EHitCheckMode::Instant)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
	// Continuous ���� OnCollisionTaskComplete���� EndAbility ȣ��
}

void UGA_HitCheckBase::OnCollisionTaskComplete(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_HitCheckBase::ProcessTargetEntry(AActor* Target, const FHitResult* OptionalHit)
{
	if (Target == nullptr) return;

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
	if (TargetASC == nullptr) return;

	if (m_AlreadyHitActors.Contains(Target)) return;
	m_AlreadyHitActors.Add(Target);

	for (const FGameplayTag& HitTypeTag : m_ReceivedTags)
	{
		const FJWGameplayEffectContainer* Container = m_HitEffectContainers.Find(HitTypeTag);
		if (Container == nullptr) continue;

		FGameplayEventData EventData;
		EventData.EventMagnitude = m_CurrentLevel;
		EventData.Instigator = GetAvatarActorFromActorInfo();
		EventData.Target = Target;
		EventData.TargetTags = m_ReceivedTags;

		FJWGameplayEffectContainerSpec ContainerSpec = MakeEffectContainerSpecFromContainer(*Container, EventData, m_CurrentLevel);

		// 히트타입 태그를 스펙에 실어 Cue/후속 시스템이 공격 타입을 식별할 수 있게 한다
		for (const FGameplayEffectSpecHandle& SpecHandle : ContainerSpec.TargetGameplayEffectSpecs)
		{
			if (SpecHandle.IsValid() == true)
			{
				SpecHandle.Data->AddDynamicAssetTag(HitTypeTag);
			}
		}

		// TargetData�� ���� �Ǿ Apply (�����̳��� ��ü Ÿ���� ���� ��� �̹� ��Ʈ�� ������� ���� ����)
		FGameplayAbilityTargetDataHandle SingleTargetHandle;
		if (OptionalHit != nullptr)
		{
			FGameplayAbilityTargetData_SingleTargetHit* HitData = new FGameplayAbilityTargetData_SingleTargetHit(*OptionalHit);
			SingleTargetHandle.Add(HitData);
		}
		else
		{
			FGameplayAbilityTargetData_ActorArray* ActorData = new FGameplayAbilityTargetData_ActorArray();
			ActorData->TargetActorArray.Add(Target);
			SingleTargetHandle.Add(ActorData);
		}
		ContainerSpec.AddTargets(TArray<FHitResult>(), TArray<AActor*>()); // �ʿ� �� ����
		ContainerSpec.TargetData = SingleTargetHandle;

		const TArray<FActiveGameplayEffectHandle> AppliedEffects = ApplyEffectContainerSpec(ContainerSpec);

		if (AppliedEffects.Num() > 0)
		{
			FGameplayEventData HitReactPayload;
			HitReactPayload.EventMagnitude = m_CurrentLevel;
			HitReactPayload.Instigator = GetAvatarActorFromActorInfo();
			HitReactPayload.TargetTags = m_ReceivedTags;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Target, m_HitReactEventTag, HitReactPayload);
		}
	}
}

#pragma endregion
