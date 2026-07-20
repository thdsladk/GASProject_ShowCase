// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_ReactBase.h"
#include "AbilitySystemJW.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayTag.h"
#include "Header/JWGameplayTag.h"
#include "FunctionLibrary/JWFunctionLibrary.h"

#include "Interface/PlayerControllerInterface.h"



UGA_ReactBase::UGA_ReactBase()
	:m_CurrentLevel(1.0f)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_ReactBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	if (CommitAbility(Handle, ActorInfo, ActivationInfo) == false)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	APawn* Pawn = CastChecked<APawn>(ActorInfo->AvatarActor.Get());
	IPlayerControllerInterface* PCI = Cast<IPlayerControllerInterface>(Pawn->GetController());
	
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (ASC == nullptr) return;

	// 캐릭터의 행동 상태에 따라서 리액트 애니메이션을 다르게 재생
	if (ASC->HasMatchingGameplayTag(JWTAG_CHARACTER_ISDEFENSE) == true)
	{
		// 방어 상태
		if (PCI != nullptr)	// 플레이어의 캐릭터 일때
		{
			if (m_DefenseReactMontage.Contains(ECombatMode(PCI->GetCombatMode())) == true)
			{
				m_CurrentMontage = m_DefenseReactMontage.Find(ECombatMode(PCI->GetCombatMode()))->Get();
			}
		}
	}
	else
	{
		// 아무런 상태도 없는 Idle일때 
		m_CurrentMontage = m_Montage;
	}

	if (TriggerEventData == nullptr) return;

	// 모션 워핑			// ContextHandle에서 Instigator를 가져오는 이유는 GameplayCue를 통해서 어빌리티가 활성화 되지만 GameplayEffect에 값을 넣어주고 있기때문.
	ComputeMotionWarping(Pawn, TriggerEventData->Instigator);

	// 공격 타입을 기반으로 리액트 애니메이션 섹션을 추출
	if (TriggerEventData->TargetTags.IsEmpty() == false)
	{
		for (auto Tag : TriggerEventData->TargetTags)
		{
			FString SectionName;
			FGameplayTag ParentTag = FGameplayTag::RequestGameplayTag("Event");
			if (Tag.MatchesTag(ParentTag) == true)
			{
				FString FullTagName = Tag.ToString();

				int32 LastDotIndex = 0;
				if (FullTagName.FindLastChar('.', LastDotIndex))
				{
					SectionName = FullTagName.RightChop(LastDotIndex + 1);
					UE_LOG(LogTemp, Log, TEXT("Last Tag Part: %s"), *SectionName);

					m_SectionNameMap.Add(Tag, *SectionName);
				}

				// (임시) 하드 코딩으로 섹션 이름을 변경해준다. 
				if (ASC->HasMatchingGameplayTag(JWTAG_CHARACTER_ALLOWPERFECTDEFENSE) == true)
				{
					SectionName = TEXT("Parry");
				}

				// Event 태그를 하나만 확인하고 break;
				m_ReactTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlayReact"), m_CurrentMontage.Get(), 1.0f, *SectionName);
				m_ReactTask->OnCompleted.AddDynamic(this, &UGA_ReactBase::OnCompleteCallback);
				m_ReactTask->OnInterrupted.AddDynamic(this, &UGA_ReactBase::OnInterruptedCallback);
				m_ReactTask->ReadyForActivation();

				break;

			}
			else
			{
				// Event 태그가 아니면 넘기기.
				continue;
			}
		}
	}
	else
	{
		// 하나도 이벤트가 없으면 취소.
		CancelAbility(Handle, ActorInfo, ActivationInfo, true);
	}
}

void UGA_ReactBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_ReactBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	// 몽타주 정지.		// 태스크는 부모에서 정리하지만 몽타주는 직접 정리해 주어야 한다. 
	MontageStop(0.2f);
}

void UGA_ReactBase::OnCompleteCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}

void UGA_ReactBase::OnInterruptedCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = true;
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility);
}

void UGA_ReactBase::OnRemovedTagCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}

void UGA_ReactBase::ComputeMotionWarping(AActor* Self, const AActor* Instigator)
{
	if(Self == nullptr || Instigator == nullptr) return;
	
	// 모션 워핑으로 다시 방향이랑 넉백을 구현했는데 [ 특정 애니메이션들은 루트모션이 없어서 안된다. ] 
	// 정규화의 순서가 중요하다. Z값을 없애고 정규화를 해야 정확한 XY기반의 반향벡터가 나올 수 있다.

	// (임시) 미는 힘을 임시로 하드코딩한다.
	const float Force = 200.f;
	JWFL::WarpKnockback(Self, Instigator, TargetActorName, m_CurrentMontage.Get(), Force);
	
}