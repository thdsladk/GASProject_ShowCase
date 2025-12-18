 // Fill out your copyright notice in the Description page of Project Settings.


#include "GA/TargetActor/TA_SphereMultiTrace.h"
#include "AbilitySystemJW.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Physics/JWCollision.h"
#include "DrawDebugHelpers.h"
#include "Attribute\CharacterSkillAttributeSet.h"
#include "Engine/OverlapResult.h"
#include "Interface/CollisionTeamInterface.h"


FGameplayAbilityTargetDataHandle ATA_SphereMultiTrace::MakeTargetData() const
{
	ACharacter* Character = CastChecked<ACharacter>(SourceActor);

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	if (ASC == nullptr)
	{
		JWGAS_LOG(LogJWGAS, Error, TEXT("ASC not found!"));
		return FGameplayAbilityTargetDataHandle();
	}

	const UCharacterSkillAttributeSet* SkillAttribute = ASC->GetSet<UCharacterSkillAttributeSet>();
	if (SkillAttribute == nullptr)
	{
		JWGAS_LOG(LogJWGAS, Error, TEXT("SkillAttribute not found!"));
		return FGameplayAbilityTargetDataHandle();
	}

	TArray<FOverlapResult> Overlaps;
	const float SkillRadius = SkillAttribute->GetSkillRange();

	FVector Origin = Character->GetActorLocation();
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ATA_SphereMultiTrace), false, Character);
	ICollisionTeamInterface* CTI = CastChecked<ICollisionTeamInterface>(Character);
	GetWorld()->OverlapMultiByChannel(Overlaps, Origin, FQuat::Identity, CTI->GetHostileCollisionTeambyChannel(), FCollisionShape::MakeSphere(SkillRadius), Params);

	TArray<TWeakObjectPtr<AActor>> HitActors;
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* HitActor = Overlap.GetActor();	//OverlapObjectHandle.FetchActor<AActor>();
		if (HitActor != nullptr && HitActors.Contains(HitActor) == false)
		{
			HitActors.Add(HitActor);
		}
	}

	FGameplayAbilityTargetData_ActorArray* ActorsData = new FGameplayAbilityTargetData_ActorArray();
	ActorsData->SetActors(HitActors);

#if ENABLE_DRAW_DEBUG

	if (m_bShowDebug)
	{
		FColor DrawColor = HitActors.Num() > 0 ? FColor::Green : FColor::Red;
		DrawDebugSphere(GetWorld(), Origin, SkillRadius, 16, DrawColor, false, 5.0f);
	}

#endif

	return FGameplayAbilityTargetDataHandle(ActorsData);
}


