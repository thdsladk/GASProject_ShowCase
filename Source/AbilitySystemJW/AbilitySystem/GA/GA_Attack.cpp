// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_Attack.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Animation/AnimInstanceBase.h"
#include "Components/CapsuleComponent.h"

#include "Data/ComboActionData.h"
#include "MotionWarpingComponent.h"
#include "Components/TargetSystemComponent.h"
#include "Header/JWHeader.h"

#include "FunctionLibrary/JWFunctionLibrary.h"

/*
	Player 전용 어빌리티. 
	플레이어 컨트롤러를 사용하는 시점에서 플레이어에게 종속적인 어빌리티가 된다. 
*/


UGA_Attack::UGA_Attack()
	:m_CurrentComboData(nullptr), m_CurrentCombo(0), m_ComboTimerHandle()
	, m_HasNextComboInput(false), m_OriginMovementMode(0)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Attack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAnimInstanceBase* AnimInstance = CastChecked<UAnimInstanceBase>(ActorInfo->GetAnimInstance());
	m_CurrentComboData = AnimInstance->GetCurrentComboActionData();
	m_CurrentMontage = AnimInstance->GetCurrentAttackMontage();

	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	ComputeMotionWarping(ActorInfo->AvatarActor.Get());
	
	m_PlayAttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlayAttack"), m_CurrentMontage.Get(), 1.0f, GetNextSection());
	m_PlayAttackTask->OnCompleted.AddDynamic(this, &UGA_Attack::OnCompleteCallback);
	m_PlayAttackTask->OnInterrupted.AddDynamic(this, &UGA_Attack::OnInterruptedCallback);
	m_PlayAttackTask->ReadyForActivation();

	StartComboTimer(); 
}

void UGA_Attack::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	// 타이머 종료를 기준으로 다음 콤보가 진행되는지 판단. 
	m_HasNextComboInput = m_ComboTimerHandle.IsValid();
}

void UGA_Attack::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_Attack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	
	// 몽타주 정지.
	MontageStop(0.25f);

	m_CurrentComboData = nullptr;
	m_CurrentCombo = 0;
	m_HasNextComboInput = false;

	// MotionWarping 타겟 제거
	JWFL::RemoveWarpTarget(ActorInfo->AvatarActor.Get(), TargetActorName);
	
	// 콤보 타이머 초기화
	m_ComboTimerHandle.Invalidate();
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
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility);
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
		// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
		AActor* SelfActor = GetAbilitySystemComponentFromActorInfo_Ensured()->GetAvatarActor();
		if (SelfActor == nullptr) return;

		ComputeMotionWarping(SelfActor);

		MontageJumpToSection(GetNextSection());
		StartComboTimer();
		m_HasNextComboInput = false;
	}

}

void UGA_Attack::ComputeMotionWarping(AActor* Actor)
{
	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	if (Actor == nullptr) return;
	
	const UTargetSystemComponent* TargetSystemComp = Actor->FindComponentByClass<UTargetSystemComponent>();
	if (TargetSystemComp == nullptr) return;

	const AActor* AutoTargetActor = TargetSystemComp->GetAutoTarget();
	
	UCapsuleComponent* SelfCapsule = Actor->FindComponentByClass<UCapsuleComponent>();
	if (SelfCapsule == nullptr) return;
	const float MinDistance = SelfCapsule->GetScaledCapsuleRadius();
	const float MaxDistance = 300.f;
	float Distance = MinDistance;
	FVector Direction{};

	if (AutoTargetActor != nullptr)
	{
		const FVector& SelfPos = Actor->GetActorLocation();
		const FVector& TargetPos = AutoTargetActor->GetActorLocation();
			
		// 자신의 캡슐 거리만 안전거리로 넣어주면 될듯하다. 
		//UCapsuleComponent* TargetCapsule = AutoTargetActor->FindComponentByClass<UCapsuleComponent>();
		//if (TargetCapsule != nullptr)
		//{
		//	MinDistance += TargetCapsule->GetScaledCapsuleRadius();
		//}

		Direction = JWFL::GetPlanarDirection(SelfPos, TargetPos);
		Distance = FVector::Dist2D(SelfPos, TargetPos);
		Distance = FMath::Clamp(Distance, MinDistance, MaxDistance);

	}
	else
	{
		// 타겟이 없으면 마우스 커서 방향으로 회전
		APawn* Pawn =CastChecked<APawn>(Actor);
		APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
		if (PC != nullptr)
		{
			Direction = JWFL::ComputeLookAtRotationFromMouse(PC).Vector();
		}

	}

	JWFL::WarpOrMove(Actor, m_CurrentMontage.Get(), TargetActorName, Actor->GetActorLocation() + (Direction * Distance), Direction.Rotation(), FVector::ZeroVector);
	
	// 디버그 시각화
	if (JWFL::IsDebugMode(Actor) == true)
	{
		JWFL::Debug_ShapeSingleByChannel(Actor, Distance, FCollisionShape::MakeSphere(25.f), true);
		JWFL::Debug_Direction(Actor, Direction, Distance, FColor::Blue);
		Debug::Print((Direction * Distance).ToString(), FColor::Green);
	}

}
