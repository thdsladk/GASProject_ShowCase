// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_Dodge.h"
#include "AbilitySystemComponent.h"
#include "Attribute/CharacterAttributeSet.h"
#include "Character/CharacterBase.h"
#include "Interface/PlayerControllerInterface.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilityTask/AT_PlayDodgeAndWait.h" 
#include "Animation/AnimInstanceBase.h"

#include "AbilitySystemJW.h"
#include "FunctionLibrary/JWFunctionLibrary.h"



UGA_Dodge::UGA_Dodge() 
	: m_Cost(0.f)
	, m_Distance(500.0)
	, m_RatioSpeed(3.f)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UGA_Dodge::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	bool bResult = Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
	if (bResult == false)
	{
		return false;
	}

	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (ASC != nullptr)
	{
		const UCharacterAttributeSet* Attribute = ASC->GetSet<UCharacterAttributeSet>();
		if (Attribute != nullptr)
		{
			if (Attribute->GetStamina() >= m_Cost)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}

	return false;
}

void UGA_Dodge::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	Super::CommitAbility(Handle, ActorInfo, ActivationInfo);

	APawn* Pawn = CastChecked<APawn>(ActorInfo->AvatarActor.Get());
	CastChecked<IPlayerControllerInterface>(Pawn->GetController())->SetControlMode(uint8(EPlayerControlMode::NoGameplayInput));
	UAnimInstanceBase* AnimInstance = CastChecked<UAnimInstanceBase>(ActorInfo->GetAnimInstance());
	m_CurrentMontage = AnimInstance->GetCurrentDodgeMontage();

	ComputeMotionWarping(Pawn);
	
	UAT_PlayDodgeAndWait* PlayDodgeTask = UAT_PlayDodgeAndWait::CreateDodgeAndWaitProxy(this, TEXT("PlayDodge"), m_CurrentMontage.Get(), 1.0f, GetDodgeSectionName());
	PlayDodgeTask->OnCompleted.AddDynamic(this, &UGA_Dodge::OnCompleteCallback);
	PlayDodgeTask->OnInterrupted.AddDynamic(this, &UGA_Dodge::OnInterruptedCallback);
	PlayDodgeTask->ReadyForActivation();

}

void UGA_Dodge::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_Dodge::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	APawn* Pawn = CastChecked<APawn>(ActorInfo->AvatarActor.Get());
	IPlayerControllerInterface* PCI = Cast<IPlayerControllerInterface>(Pawn->GetController());
	if (PCI != nullptr)
	{
		PCI->SetControlMode(uint8(EPlayerControlMode::NormalMode));
	}

	// 몽타주 정지.
	MontageStop(0.25f);
}

void UGA_Dodge::OnCompleteCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);

}

void UGA_Dodge::OnInterruptedCallback()
{
	bool bReplicatedEndAbility = true;
	bool bWasCancelled = true;
	CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility);

}

FName UGA_Dodge::GetDodgeSectionName()
{
	return FName(TEXT("Dodge"));
}

void UGA_Dodge::ComputeMotionWarping(AActor* Actor)
{
	if (Actor == nullptr) return;

	// Compute Direction
	APawn* Pawn = CastChecked<APawn>(GetAvatarActorFromActorInfo());
	FVector2D Dir2D = CastChecked<IPlayerControllerInterface>(Pawn->GetController())->GetCachedInputVector().GetSafeNormal();
	FVector Dir3D = FVector(Dir2D, 0.f);

	// Compute Distance
	FVector Start = Pawn->GetActorLocation();
	FVector End = Start + (Dir3D * m_Distance);

	FCollisionQueryParams Params(FName("DodgeTrace"), false, Pawn);

	FHitResult Hit;
	bool bHit = Pawn->GetWorld()->LineTraceSingleByChannel(
		Hit,
		Start,
		End,
		ECC_Visibility,
		Params
	);

	FVector Destination;
	if (bHit == true)
	{
		// 충돌한 지점 바로 앞까지 이동
		Destination = Hit.Location - Dir3D * 10.f; // 살짝 여유를 둠
	}
	else
	{
		// 충돌 없으면 원래 계산한 End 사용
		Destination = End;
	}

	JWFL::WarpOrMove(Actor, m_CurrentMontage.Get(), TargetActorName, Destination, Dir3D.Rotation());
}