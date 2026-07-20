// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_Defense.h"
//#include "GameFramework/Character.h"
#include "GameFramework/Actor.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
//#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstanceBase.h"
#include "Header/JWGameplayTag.h"

#include "TargetActor/TA_Trace.h"
#include "AbilityTask/AT_Trace.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Attribute/CharacterAttributeSet.h"
#include "AbilitySystemJW.h"
#include "Header/JWHeader.h"
#include "Components/TargetSystemComponent.h"
#include "FunctionLibrary/JWFunctionLibrary.h"


UGA_Defense::UGA_Defense()
	:m_IsDefending(false)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Defense::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAnimInstanceBase* AnimInstance = CastChecked<UAnimInstanceBase>(ActorInfo->GetAnimInstance());
	m_CurrentMontage = AnimInstance->GetCurrentDefenseMontage();

	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	ComputeMotionWarping(ActorInfo->AvatarActor.Get());

	m_IsDefending = true;

	m_PlayDefenseTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlayDefense"), m_CurrentMontage.Get(), 1.0f, FName(TEXT("Start")));
	m_PlayDefenseTask->OnCompleted.AddDynamic(this, &UGA_Defense::OnCompleteCallback);
	m_PlayDefenseTask->OnInterrupted.AddDynamic(this, &UGA_Defense::OnInterruptedCallback);
	m_PlayDefenseTask->ReadyForActivation();
}

void UGA_Defense::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	if (m_IsDefending == true)
	{
		m_IsDefending = false;
		MontageJumpToSection(FName(TEXT("End")));

	}
	else
	{
		return;
	}
}

void UGA_Defense::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_Defense::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// 몽타주 정지.
	MontageStop(0.25f);
	
	if (IsValid(m_PlayDefenseTask) == true)
	{
		m_PlayDefenseTask->EndTask();
		m_PlayDefenseTask = nullptr;
	}

	if(IsValid(m_WaitHitEventTask) == true)
	{
		m_WaitHitEventTask->EndTask();
		m_WaitHitEventTask = nullptr;
	}

	JWFL::RemoveWarpTarget(ActorInfo->AvatarActor.Get(), TargetActorName);
}

void UGA_Defense::OnCompleteCallback()
{
	//JWGAS_LOG(LogJWGAS, Log, TEXT("CurrentShootState : %d , Time : %lf"), m_ShootState,GetWorld()->GetRealTimeSeconds());
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);

}

void UGA_Defense::OnInterruptedCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = true;
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility);
}

void UGA_Defense::ComputeMotionWarping(AActor* Actor)
{
	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	// (기록) 루트모션을 활성화한 몽타주는 모든 이동이 제한된다. (루트모션이 활성화 되면서 활성화 하지 않은 몽타주내 다른 시퀀스도 영향을 받는듯하다. ) 
	const UTargetSystemComponent* TargetSystemComp = Actor->FindComponentByClass<UTargetSystemComponent>();
	if(TargetSystemComp == nullptr) return;
	
	AActor* TargetActor = TargetSystemComp->GetTargetActor();
	if (TargetActor != nullptr)
	{
		const FVector Direction = JWFL::GetPlanarDirection(Actor->GetActorLocation(), TargetActor->GetActorLocation());
		JWFL::WarpOrMove(Actor, m_CurrentMontage.Get(), TargetActorName, Actor->GetActorLocation(), Direction.Rotation(), FVector::ZeroVector);

	}
	else
	{
		// 타겟이 없으면 마우스 커서 방향으로 회전
		APawn* Pawn = CastChecked<APawn>(Actor);
		APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
		if (PC != nullptr)
		{
			FRotator NewRotator = UJWFunctionLibrary::ComputeLookAtRotationFromMouse(PC);
			JWFL::WarpOrMove(Actor, m_CurrentMontage.Get(), TargetActorName, Pawn->GetActorLocation(), NewRotator, FVector::ZeroVector);

		}
	}
	
}