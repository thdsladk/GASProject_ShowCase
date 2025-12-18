// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/TargetActor/TA_Trace.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Attribute/CharacterAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "AbilitySystemJW.h"
#include "Physics/JWCollision.h"
#include "Tag/JWGameplayTag.h"
#include "Interface/CollisionTeamInterface.h"

#include "FunctionLibrary/GASFunctionLibrary.h"

ATA_Trace::ATA_Trace()
	:m_bShowDebug(false)
{

}

void ATA_Trace::StartTargeting(UGameplayAbility* Ability)
{
	Super::StartTargeting(Ability);

	SourceActor = Ability->GetCurrentActorInfo()->AvatarActor.Get();
}

void ATA_Trace::ConfirmTargetingAndContinue()
{
	if (SourceActor)
	{
		MakeCollisionShape();
		FGameplayAbilityTargetDataHandle DataHandle = MakeTargetData();
		TargetDataReadyDelegate.Broadcast(DataHandle);
	}
}

FGameplayAbilityTargetDataHandle ATA_Trace::MakeTargetData() const
{
	ACharacter* Character = CastChecked<ACharacter>(SourceActor);

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	if (ASC == nullptr)
	{
		JWGAS_LOG(LogJWGAS, Error, TEXT("ASC not found!"));
		return FGameplayAbilityTargetDataHandle();
	}

	const UCharacterAttributeSet* AttributeSet = ASC->GetSet<UCharacterAttributeSet>();
	if (AttributeSet == nullptr)
	{
		JWGAS_LOG(LogJWGAS, Error, TEXT("CharacterAttributeSet not found!"));
		return FGameplayAbilityTargetDataHandle();
	}

	float Range = AttributeSet->GetAttackRange();
	float Radius = AttributeSet->GetAttackRadius();

	bool HitDetected = false;
	FHitResult OutHitResult;

	//FCollisionShape Collision = FCollisionShape::MakeSphere(Radius);
	

	// 각 캐릭터의 팀에 의해서 충돌 채널을 결정할 수 있도록 하자 
	ICollisionTeamInterface* CTI = CastChecked<ICollisionTeamInterface>(Character);
	HitDetected = UGASFunctionLibrary::CheckCollisionTrace_SweepSingleByChannel(SourceActor, Range, m_CollisionShape.CollisionShape, CTI->GetHostileCollisionTeambyChannel(), OutHitResult, FName("ATA_Trace"));
	//HitDetected = UGASFunctionLibrary::CheckCollisionTrace_SweepSingleByChannel(SourceActor, Range, Collision, CCHANNEL_JWACTION, OutHitResult, FName("ATA_Trace"));

	FGameplayAbilityTargetDataHandle DataHandle;
	if (HitDetected == true)
	{
		FGameplayAbilityTargetData_SingleTargetHit* TargetData = new FGameplayAbilityTargetData_SingleTargetHit(OutHitResult);
		DataHandle.Add(TargetData);
	}

#if ENABLE_DRAW_DEBUG

	if (m_bShowDebug == true)
	{
		UGASFunctionLibrary::Debug_SweepSingleByChannel(SourceActor, Range, m_CollisionShape.CollisionShape, HitDetected);
	}

#endif

	return DataHandle;
}

void ATA_Trace::MakeCollisionShape()
{
	m_CollisionShape.MakeCollisionShape();
}