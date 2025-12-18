// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/Task/AT_Trace.h"
#include "AbilitySystemComponent.h"
#include "GA/TargetActor/TA_Trace.h"

UAT_Trace::UAT_Trace()
{
}

UAT_Trace* UAT_Trace::CreateTask(UGameplayAbility* OwningAbility, TSubclassOf<ATA_Trace> TargetActorClass)
{
	UAT_Trace* NewTask = NewAbilityTask<UAT_Trace>(OwningAbility);
	NewTask->m_TargetActorClass = TargetActorClass;
	return NewTask;
}

void UAT_Trace::Activate()
{
	Super::Activate();

	SpawnAndInitializeTargetActor();
	FinalizeTargetActor();

	SetWaitingOnAvatar();
}

void UAT_Trace::OnDestroy(bool AbilityEnded)
{
	if (m_SpawnedTargetActor != nullptr)
	{
		if (UAbilitySystemComponent* ASC = AbilitySystemComponent.Get())
		{
			ASC->SpawnedTargetActors.Remove(m_SpawnedTargetActor);
		}

		m_SpawnedTargetActor->Destroy();

	}

	Super::OnDestroy(AbilityEnded);
}

void UAT_Trace::SpawnAndInitializeTargetActor()
{
	m_SpawnedTargetActor = Cast<ATA_Trace>(Ability->GetWorld()->SpawnActorDeferred<AGameplayAbilityTargetActor>(m_TargetActorClass, FTransform::Identity, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn));
	if (m_SpawnedTargetActor != nullptr)
	{
		m_SpawnedTargetActor->SetShowDebug(true);
		m_SpawnedTargetActor->TargetDataReadyDelegate.AddUObject(this, &UAT_Trace::OnTargetDataReadyCallback);
	}
	else
	{
		OnTargetDataReadyCallback(FGameplayAbilityTargetDataHandle());
	}
}

void UAT_Trace::FinalizeTargetActor()
{
	UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
	if (ASC != nullptr)
	{
		if (m_SpawnedTargetActor != nullptr)
		{
			const FTransform SpawnTransform = ASC->GetAvatarActor()->GetTransform();
			m_SpawnedTargetActor->FinishSpawning(SpawnTransform);

			ASC->SpawnedTargetActors.Push(m_SpawnedTargetActor);
			m_SpawnedTargetActor->StartTargeting(Ability);
			m_SpawnedTargetActor->ConfirmTargeting();
		}
	}
}

void UAT_Trace::OnTargetDataReadyCallback(const FGameplayAbilityTargetDataHandle& DataHandle)
{
 	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnComplete.Broadcast(DataHandle);
	}

	EndTask();
}