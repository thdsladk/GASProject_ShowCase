// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_ReactBase.h"
#include "AbilitySystemJW.h"
#include "Character/CharacterBase.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

#include "Animation/AnimInstanceBase.h"
#include "MotionWarpingComponent.h"
#include "Components/TargetSystemComponent.h"


UGA_ReactBase::UGA_ReactBase()
	:m_CurrentLevel(1.0f)
{
}

void UGA_ReactBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacterBase* Character = CastChecked<ACharacterBase>(ActorInfo->AvatarActor.Get());

	// 바라보는 방향을 세팅해줘야한다. 모션워핑을 제거한 상태니까 ... 
	const AActor* Instigator = TriggerEventData->Instigator;
	FVector Dir = (Instigator->GetActorLocation() - Character->GetActorLocation()).GetSafeNormal();
	Dir.Z = 0.0;
	//Character->SetActorRotation(Dir.Rotation());
	Character->GetController()->SetControlRotation(Dir.Rotation());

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
		}
		

		UAbilityTask_PlayMontageAndWait* PlayAttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("PlayReact"), m_Montage, 1.0f, *SectionName);
		PlayAttackTask->OnCompleted.AddDynamic(this, &UGA_ReactBase::OnCompleteCallback);
		PlayAttackTask->OnInterrupted.AddDynamic(this, &UGA_ReactBase::OnInterruptedCallback);
		PlayAttackTask->ReadyForActivation();

	}





}

void UGA_ReactBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_ReactBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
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
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}
