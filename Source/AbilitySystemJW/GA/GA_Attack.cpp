// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_Attack.h"
#include "Character/CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Animation/AnimInstanceBase.h"

#include "Data/ComboActionData.h"
#include "MotionWarpingComponent.h"
#include "Components/TargetSystemComponent.h"


UGA_Attack::UGA_Attack()
	:m_CurrentComboData(nullptr), m_CurrentCombo(0), m_ComboTimerHandle()
	, m_HasNextComboInput(false), m_OriginMovementMode(0)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Attack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacterBase* Character = CastChecked<ACharacterBase>(ActorInfo->AvatarActor.Get());
	UAnimInstanceBase* AnimInstance = CastChecked<UAnimInstanceBase>(Character->GetMesh()->GetAnimInstance());
	m_CurrentComboData = AnimInstance->GetCurrentComboActionData();

	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	AActor* TargetActor = Character->GetTargetSystemComponent()->GetTargetActor();
	if (TargetActor != nullptr)
	{
		FVector Direction = (TargetActor->GetActorLocation() - Character->GetActorLocation()).GetSafeNormal();
		Direction.Z = 0.0;

		Character->GetMotionWarpingComp().AddOrUpdateWarpTargetFromLocationAndRotation(FName(TEXT("TargetActor")), Character->GetActorLocation(), Direction.Rotation());
		
	}
	


	UAbilityTask_PlayMontageAndWait* PlayAttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlayAttack"), AnimInstance->GetCurrentAttackMontage(), 1.0f, GetNextSection());
	PlayAttackTask->OnCompleted.AddDynamic(this, &UGA_Attack::OnCompleteCallback);
	PlayAttackTask->OnInterrupted.AddDynamic(this, &UGA_Attack::OnInterruptedCallback);
	PlayAttackTask->ReadyForActivation();

	StartComboTimer(); 
}

void UGA_Attack::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	if (m_ComboTimerHandle.IsValid() == false)
	{
		m_HasNextComboInput = false;
	}
	else
	{
		m_HasNextComboInput = true;
	}

}

void UGA_Attack::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);

}

void UGA_Attack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	m_CurrentComboData = nullptr;
	m_CurrentCombo = 0;
	m_HasNextComboInput = false;

}

void UGA_Attack::OnCompleteCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);

}

void UGA_Attack::OnInterruptedCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = true;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);

}

FName UGA_Attack::GetNextSection()
{
	m_CurrentCombo = FMath::Clamp(m_CurrentCombo + 1, 1, m_CurrentComboData->m_MaxComboCount);
	FName NextSection = *FString::Printf(TEXT("%s%d"), *m_CurrentComboData->m_MontageSectionNamePrefix, m_CurrentCombo);
	return NextSection;

}

void UGA_Attack::StartComboTimer()
{
	int32 ComboIndex = m_CurrentCombo - 1;
	ensure(m_CurrentComboData->m_EffectiveFrameCount.IsValidIndex(ComboIndex));

	const float ComboEffectiveTime = m_CurrentComboData->m_EffectiveFrameCount[ComboIndex] / m_CurrentComboData->m_FrameRate;
	if (ComboEffectiveTime > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(m_ComboTimerHandle, this, &UGA_Attack::CheckComboInput, ComboEffectiveTime, false);
	}

}

void UGA_Attack::CheckComboInput()
{
	m_ComboTimerHandle.Invalidate();
	if (m_HasNextComboInput == true)
	{
		MontageJumpToSection(GetNextSection());
		StartComboTimer();
		m_HasNextComboInput = false;
	}

}
