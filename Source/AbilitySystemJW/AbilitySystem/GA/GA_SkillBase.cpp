// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_SkillBase.h"
//#include "GameFramework/Pawn.h"
#include "GameFramework/Pawn.h"
#include "Data/DA_SkillData.h"
#include "AbilitySystemComponent.h"
#include "Actor/IndicatorBase.h"
//#include "Components/StaticMeshComponent.h"
#include "FunctionLibrary/JWFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Header/JWGameplayTag.h"
#include "TargetActor/TA_Base.h"
#include "AbilityTask/AT_WaitTargetData_Skill.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "Kismet/KismetMathLibrary.h"
#include "Attribute/CharacterSkillAttributeSet.h"

#include "MotionWarpingComponent.h"
#include "Components/TargetSystemComponent.h"
#include "Components/DecalComponent.h"

// Task 관련 헤더
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"

// 플레이어 전용 코드 
#include "Interface/PlayerControllerInterface.h"

/*
	내부에서 플레이어 전용 코드를 꽤 많이 쓰고 있어서 범용 스킬 베이스로 만들려면 수정이 많이 필요하다. 

	스킬 어빌리티 역할 : 1. 태스크 생성 및 관리 2. Indicator 생성 및 관리 3.TargetSystem의 세팅을 가져와서 적용하기 [ MotionWarping에 적용 ] 


*/



UGA_SkillBase::UGA_SkillBase() :
	m_IndicatorClass(nullptr),
	m_OriginMovementMode(0U),
	m_CurrentCombatMode(0U),
	m_SkillSpeedRatio(1.f),
	m_TargetSystemComp(nullptr),
	m_ConfirmationType(EGameplayTargetingConfirmation::Instant)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_SkillBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//Super::CommitAbility(Handle, ActorInfo, ActivationInfo);		// GA_ActionAbilityBase에서 호출 하고 있다.

	APawn* Pawn = CastChecked<APawn>(ActorInfo->AvatarActor.Get());
	IPlayerControllerInterface* PCI = CastChecked<IPlayerControllerInterface>(Pawn->GetController());
	m_CurrentCombatMode = PCI->GetCombatMode();
	
	// Target System Component 캐싱.
	m_TargetSystemComp = Pawn->FindComponentByClass<UTargetSystemComponent>();
	if (m_TargetSystemComp == nullptr) return;

	// 스킬 타겟데이터 등록 
	m_TargetSystemComp->SetCurrentTargetData(m_SkillData->TargetData);
	m_TargetSystemComp->SetTargetActorClass(m_SkillTargetActorClass);

	// Init Skill Effect 적용
	if (m_InitSkillEffect != nullptr)
	{
		UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo_Ensured();
		FGameplayEffectContextHandle EffectContextHandle = ASC->MakeEffectContext();
		EffectContextHandle.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = ASC->MakeOutgoingSpec(m_InitSkillEffect, 1.f, EffectContextHandle);
		if (EffectSpecHandle.IsValid())
		{
			ASC->BP_ApplyGameplayEffectSpecToSelf(EffectSpecHandle);
		}
	}


	// 타겟액터를 생성하기 위한 태스크 생성
	UAT_WaitTargetData_Skill* RecticleAndCornfirm = Cast<UAT_WaitTargetData_Skill>(UAT_WaitTargetData_Skill::WaitTargetData(this,FName("RecticleAndConfirm"), m_ConfirmationType, m_IndicatorTargetActorClass));
	if (RecticleAndCornfirm != nullptr)
	{
		RecticleAndCornfirm->ValidData.AddDynamic(this, &UGA_SkillBase::PlaySkill_TargetData);
		RecticleAndCornfirm->Cancelled.AddDynamic(this, &UGA_SkillBase::CancelSkill_TargetData);
		RecticleAndCornfirm->ReadyForActivation();
	}

}

void UGA_SkillBase::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	// 발동된 상태에서 한번더 키입력을 할 경우 스킬이 시전되도록 구성 . 
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);

}

void UGA_SkillBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_SkillBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// 몽타주 정지.
	MontageStop(0.25f);

	// MotionWarping 타겟 제거
	AActor* Actor = ActorInfo->AvatarActor.Get();
	JWFL::RemoveWarpTarget(Actor, TargetActorName);

	// 타게팅 종료
	UTargetSystemComponent* TSC = Actor->FindComponentByClass<UTargetSystemComponent>();
	if(TSC != nullptr)
	{
		TSC->EndTargeting();
	}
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
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility);
}

void UGA_SkillBase::PlaySkill()
{	
	m_PlaySkillTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlaySkill"), m_SkillMontage, 1.0f, m_SectionName);
	m_PlaySkillTask->OnCompleted.AddDynamic(this, &UGA_SkillBase::OnCompleteCallback);
	m_PlaySkillTask->OnInterrupted.AddDynamic(this, &UGA_SkillBase::OnInterruptedCallback);
	m_PlaySkillTask->ReadyForActivation();
}

void UGA_SkillBase::PlaySkill_TargetData(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
	APawn* Pawn = CastChecked<APawn>(GetAvatarActorFromActorInfo());

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	const UCharacterSkillAttributeSet* AttributeSet = ASC->GetSet<UCharacterSkillAttributeSet>();
	if (AttributeSet == nullptr) return;
	// (임시) 라이프사이클 임시 대용 
	float SKillLifeCycle = 1.f;

	ComputeMotionWarping(Pawn);

	// 여기에서 Indicator로 넘어가자.
	if (m_IndicatorClass != nullptr)
	{
		// Indicator Section
		m_Indicator = GetWorld()->SpawnActorDeferred<AIndicatorBase>(m_IndicatorClass, FTransform::Identity, Pawn, Pawn, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

		FVector SpawnLocation = Pawn->GetActorLocation();
		FVector DesiredSize(1.0, 1.0, 1.0);
		// 0U은 Rectangle , 1U는 Circle로 표현할 예정.
		// 원하는 크기 절대값 (cm 단위)
		if (m_Indicator->GetIndicatorShape() == 0U)
		{
			DesiredSize.X = 100.0;					// 이 값이 커야 바닥에 잘 붙는다.
			DesiredSize.Y = AttributeSet->GetSkillRadius();
			DesiredSize.Z = AttributeSet->GetSkillRange();
		}
		else
		{
			//DesiredSize *= m_SkillData->Range;
			DesiredSize.X = 100.0;
			DesiredSize.Y = AttributeSet->GetSkillRange();
			DesiredSize.Z = AttributeSet->GetSkillRange();
		}
		m_Indicator->GetDecal()->DecalSize = DesiredSize;
		// SetLifeCycle
		m_Indicator->SetLifeCycle(SKillLifeCycle);

		FRotator LookAtRotation = Pawn->GetActorRotation();
		// 마우스 위치로 방향을 계산
		if (m_ConfirmationType == EGameplayTargetingConfirmation::UserConfirmed)
		{
			FVector DestPos = JWFL::ComputePositionFromMouse(Pawn);
			LookAtRotation = UKismetMathLibrary::FindLookAtRotation(Pawn->GetActorLocation(), DestPos);
		}

		// Rectangle의 경우 스킬 범위의 절반만큼 앞으로 이동시켜서 스폰한다.
		if(m_Indicator->GetIndicatorShape() == 0U)
		{
			SpawnLocation += LookAtRotation.Vector() * (AttributeSet->GetSkillRange());// *0.7f);
		}

		// 앞에서 계산한 ScaleFactor 사용
		FTransform SpawnTransform(LookAtRotation, SpawnLocation);
		m_Indicator->FinishSpawning(SpawnTransform);

		m_IndicatorTask = UAbilityTask_WaitDelay::WaitDelay(this, SKillLifeCycle);
		m_IndicatorTask->OnFinish.AddDynamic(this, &UGA_SkillBase::PlaySkill);
		m_IndicatorTask->ReadyForActivation();
		
	}
	else
	{
		// Indicator가 없으면 바로 스킬 모션 재생
		PlaySkill();
	}
}

void UGA_SkillBase::CancelSkill_TargetData(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true);
}

void UGA_SkillBase::ComputeMotionWarping_Implementation(AActor* Actor)
{
	/*
		이동 기능이 존재하는지로 구분
		자식에서 재정의해서 블루프린트에서 스킬별로 이동 기능을 각자 구현하도록 설계. ( 네이티브 코드단에서는 디폴트 구현만 한다. )
	*/
	ATA_Base* TargetActor = Cast<ATA_Base>(m_TargetSystemComp->GetTargetActor());
	if (TargetActor != nullptr)
	{
		const FTransform& StartTransform = TargetActor->StartLocation.LiteralTransform;
		// 타게팅 시스템을 통해서 타겟을 바라보도록 모션워핑 설정
		JWFL::WarpOrMove(Actor, m_SkillMontage, TargetActorName, StartTransform.GetLocation(), StartTransform.GetRotation().Rotator());
	}
	else
	{
		// 아직은 타겟액터가 비활성화 되면 아무것도 하지 않는다. 
	}
}
