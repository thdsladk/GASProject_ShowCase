// Fill out your copyright notice in the Description page of Project Settings.


#include "GC/GC_AttackHit.h"
#include "Particles/ParticleSystem.h"
#include "Kismet/GameplayStatics.h"

UGC_AttackHit::UGC_AttackHit()
{
}

bool UGC_AttackHit::OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
	const FHitResult* HitResult = Parameters.EffectContext.GetHitResult();
	if (HitResult)
	{
		UGameplayStatics::SpawnEmitterAtLocation(Target, ParticleSystem, HitResult->ImpactPoint, FRotator::ZeroRotator, true);
	}
	else
	{
		if (const FGameplayEffectContext* EfffectContext = Parameters.EffectContext.Get())
		{
			if (EfffectContext->GetActors().IsEmpty() == false)
			{
				for (const auto& TargetActor : EfffectContext->GetActors())
				{
					if (TargetActor.Get())
					{
						UGameplayStatics::SpawnEmitterAtLocation(Target, ParticleSystem, TargetActor.Get()->GetActorLocation(), FRotator::ZeroRotator, true);
					}
				}
			}
			
		}
		
	}

	return false;
}
