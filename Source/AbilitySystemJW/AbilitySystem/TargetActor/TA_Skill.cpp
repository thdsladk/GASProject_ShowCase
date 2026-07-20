// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetActor/TA_Skill.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "FunctionLibrary/JWFunctionLibrary.h"
#include "Header/GASStructTypes.h"
#include "Components/TargetSystemComponent.h"
#include "Kismet/KismetMathLibrary.h"


/*
	스킬 타겟액터 역할 : 
*/

FGameplayAbilityTargetDataHandle ATA_Skill::MakeTargetData() const
{
	return FGameplayAbilityTargetDataHandle();
}

FGameplayAbilityTargetDataHandle ATA_JWTrace::MakeTargetData() const
{
	bool HitDetected = false;
	FHitResult OutHitResult;

	const FTransform& StartTransform = StartLocation.LiteralTransform;
	FVector End = StartTransform.GetLocation() + (StartTransform.GetRotation().GetForwardVector() * m_Range);

	// 각 캐릭터의 팀에 의해서 충돌 채널을 결정할 수 있도록 하자 
	HitDetected = UJWFunctionLibrary::CheckCollisionTrace_SweepSingleByChannel(SourceActor, StartTransform.GetLocation(), End, m_TargetData.CollisionShape.CollisionShape, m_CollisionChannel, OutHitResult, FName("ATA_Skill_JWTrace"), m_bIgnoreSelf);

	FGameplayAbilityTargetDataHandle DataHandle;

	if (HitDetected == true)
	{
		FGameplayAbilityTargetData_SingleTargetHit* TargetData = new FGameplayAbilityTargetData_SingleTargetHit(OutHitResult);
		DataHandle.Add(TargetData);
	}

#if ENABLE_DRAW_DEBUG

	if (UJWFunctionLibrary::IsDebugMode(SourceActor) == true)
	{
		UJWFunctionLibrary::Debug_ShapeSingleByChannel(SourceActor, m_Range, m_TargetData.CollisionShape.CollisionShape, HitDetected);
	}

#endif


	return DataHandle;
}

FGameplayAbilityTargetDataHandle ATA_JWMultiTrace::MakeTargetData() const
{
	bool HitDetected = false;
	TArray<FHitResult> OutHitResults;
	FGameplayAbilityTargetData_ActorArray* ActorsData = nullptr;
	TArray<TWeakObjectPtr<AActor>> HitActors;

	const FTransform& StartTransform = StartLocation.LiteralTransform;
	FVector End = StartTransform.GetLocation() + (StartTransform.GetRotation().GetForwardVector() * m_Range);

	// 각 캐릭터의 팀에 의해서 충돌 채널을 결정할 수 있도록 하자 
	HitDetected = UJWFunctionLibrary::CheckCollisionTrace_SweepMultiByChannel(SourceActor, StartTransform.GetLocation(), End, 
	m_TargetData.CollisionShape.CollisionShape, m_CollisionChannel, OutHitResults, FName("ATA_JWMultiTrace"), m_bIgnoreSelf);

	if (HitDetected == true)
	{
		for (const FHitResult& HitResult : OutHitResults)
		{
			AActor* HitActor = HitResult.GetActor();	//OverlapObjectHandle.FetchActor<AActor>();
			if (HitActor != nullptr && HitActors.Contains(HitActor) == false)
			{
				HitActors.Add(HitActor);
			}
		}

		ActorsData = new FGameplayAbilityTargetData_ActorArray();
		ActorsData->SetActors(HitActors);
	}


#if ENABLE_DRAW_DEBUG

	if (UJWFunctionLibrary::IsDebugMode(SourceActor) == true)
	{
		for (auto& HitResult : OutHitResults)
		{
			UJWFunctionLibrary::Debug_ShapeSingleByChannel(SourceActor, HitResult.ImpactPoint, m_TargetData.CollisionShape.CollisionShape, HitDetected);
		}
	}

#endif

	return FGameplayAbilityTargetDataHandle(ActorsData);
}

FGameplayAbilityTargetDataHandle ATA_JWRadius::MakeTargetData() const
{
	TArray<FOverlapResult> Overlaps;
	bool HitDetected = false;

	const FTransform& StartTransform = StartLocation.LiteralTransform;
	HitDetected = UJWFunctionLibrary::CheckCollisionTrace_OverlapMultiByChannel(SourceActor, StartTransform.GetLocation(), m_TargetData.CollisionShape.CollisionShape, m_CollisionChannel, Overlaps, FName("ATA_JWRadius"));
	TArray<TWeakObjectPtr<AActor>> HitActors;
	FGameplayAbilityTargetData_ActorArray* ActorsData = nullptr;

	if (HitDetected == true)
	{
		for (const FOverlapResult& Overlap : Overlaps)
		{
			AActor* HitActor = Overlap.GetActor();	//OverlapObjectHandle.FetchActor<AActor>();
			if (HitActor != nullptr && HitActors.Contains(HitActor) == false)
			{
				HitActors.Add(HitActor);
			}
		}
		ActorsData = new FGameplayAbilityTargetData_ActorArray();
		ActorsData->SetActors(HitActors);
	}
#if ENABLE_DRAW_DEBUG

	if (UJWFunctionLibrary::IsDebugMode(SourceActor) == true)
	{
		FCollisionShape Shape;
		Shape.MakeSphere(100.f);
		Shape.SetShape(ECollisionShape::Sphere, FVector{ 100.f,0.f,0.f });
		for (const FOverlapResult& Overlap : Overlaps)
		{
			UJWFunctionLibrary::Debug_ShapeSingleByChannel(SourceActor, Overlap.GetActor()->GetActorLocation(), Shape, HitDetected);
		}
	}

#endif

	return FGameplayAbilityTargetDataHandle(ActorsData);
}
