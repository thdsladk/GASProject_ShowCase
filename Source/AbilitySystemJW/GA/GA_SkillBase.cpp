// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_SkillBase.h"
#include "Character/CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

#include "MotionWarpingComponent.h"
#include "Components/TargetSystemComponent.h"
// 플레이어 전용 코드 
#include "Interface/PlayerControllerInterface.h"


UGA_SkillBase::UGA_SkillBase()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	for (uint8 i = 0U; i < uint8(ECombatMode::End); i++)
	{
		m_Montages.Add(ECombatMode(i), nullptr);
	}
}

void UGA_SkillBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacterBase* Character = CastChecked<ACharacterBase>(ActorInfo->AvatarActor.Get());
	IPlayerControllerInterface* PCI = CastChecked<IPlayerControllerInterface>(Character->GetController());
	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	AActor* TargetActor = Character->GetTargetSystemComponent()->GetTargetActor();
	if (TargetActor != nullptr)
	{
		FVector Direction = (TargetActor->GetActorLocation() - Character->GetActorLocation()).GetSafeNormal();
		Direction.Z = 0.0;

		Character->GetMotionWarpingComp().AddOrUpdateWarpTargetFromLocationAndRotation(FName(TEXT("TargetActor")), Character->GetActorLocation(), Direction.Rotation());

	}


	UAbilityTask_PlayMontageAndWait* PlayAttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlaySkill"), m_Montages[ECombatMode(PCI->GetCombatMode())], 1.0f, m_SectionName);
	PlayAttackTask->OnCompleted.AddDynamic(this, &UGA_SkillBase::OnCompleteCallback);
	PlayAttackTask->OnInterrupted.AddDynamic(this, &UGA_SkillBase::OnInterruptedCallback);
	PlayAttackTask->ReadyForActivation();

	//StartComboTimer();
}

void UGA_SkillBase::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
}

void UGA_SkillBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_SkillBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_SkillBase::OnCompleteCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}

void UGA_SkillBase::OnInterruptedCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = true;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}
