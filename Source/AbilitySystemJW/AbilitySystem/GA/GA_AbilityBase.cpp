// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_AbilityBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/PawnCombatComponent.h"
#include "Animation/AnimInstanceBase.h"
//#include "GameFramework/Character.h"
#include "Character/CharacterBase.h"
#include "TargetActor/JWTargetType.h"

UGA_AbilityBase::UGA_AbilityBase() :
	m_AbilityActivationPolicy(EJWAbilityActivationPolicy::OnTriggered)
{
}

void UGA_AbilityBase::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	if (m_AbilityActivationPolicy == EJWAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && Spec.IsActive() == false)
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UGA_AbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	if(m_AbilityActivationPolicy == EJWAbilityActivationPolicy::OnGiven)
	{
		// 여기서 OnGiven 정책일 경우, 어빌리티가 끝나면 해당 어빌리티를 제거하는 부분이  
		// 맞는지 생각해보자. 항상 언제나 부여되는 순간 발동하고 제거되는게 맞는지.
		// 따로 제거 정책도 만들어서 제거되는 방식도 세팅해주는 것이 맞는지
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UPawnCombatComponent* UGA_AbilityBase::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();
}

UAbilitySystemComponent* UGA_AbilityBase::GetJWAbilitySystemComponentFromActorInfo() const
{
	return (CurrentActorInfo->AbilitySystemComponent).Get();
}

UAnimInstanceBase* UGA_AbilityBase::GetAnimInstanceBaseFromActorInfo() const
{
	UAnimInstanceBase* AnimInstance = CastChecked<UAnimInstanceBase>(CurrentActorInfo->AnimInstance.Get());
	if(AnimInstance != nullptr)
		return AnimInstance;
	//AActor* AvatarActor = GetAvatarActorFromActorInfo();
	//if (AvatarActor != nullptr)
	//{
	//	ACharacter* Character = Cast<ACharacter>(AvatarActor);
	//	if (Character != nullptr)
	//	{
	//		UAnimInstanceBase* AnimInstance = Cast<UAnimInstanceBase>(Character->GetMesh()->GetAnimInstance());
	//		if (AnimInstance != nullptr)
	//			return AnimInstance;
	//	}
	//}
	return nullptr;
}

FActiveGameplayEffectHandle UGA_AbilityBase::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

	check(TargetASC && InSpecHandle.IsValid());

	return GetJWAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(
		*InSpecHandle.Data,
		TargetASC
	);
}

FActiveGameplayEffectHandle UGA_AbilityBase::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, EJWSuccessType& OutSuccessType)
{
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = NativeApplyEffectSpecHandleToTarget(TargetActor, InSpecHandle);

	OutSuccessType = ActiveGameplayEffectHandle.WasSuccessfullyApplied() ? EJWSuccessType::Successful : EJWSuccessType::Failed;

	return ActiveGameplayEffectHandle;
}

FJWGameplayEffectContainerSpec UGA_AbilityBase::MakeEffectContainerSpecFromContainer(const FJWGameplayEffectContainer& Container, const FGameplayEventData& EventData, int32 OverrideGameplayLevel)
{
	// First figure out our actor info
	FJWGameplayEffectContainerSpec ReturnSpec;
	AActor* OwningActor = GetOwningActorFromActorInfo();
	ACharacterBase* OwningCharacter = CastChecked<ACharacterBase>(OwningActor);
	UAbilitySystemComponent* OwningASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwningActor);
	
	if (OwningASC)
	{
		// If we have a target type, run the targeting logic. This is optional, targets can be added later
		if (Container.TargetType.Get())
		{
			TArray<FHitResult> HitResults;
			TArray<AActor*> TargetActors;
			const UJWTargetType* TargetTypeCDO = Container.TargetType.GetDefaultObject();
			AActor* AvatarActor = GetAvatarActorFromActorInfo();
			TargetTypeCDO->GetTargets(OwningCharacter, AvatarActor, EventData, HitResults, TargetActors);
			ReturnSpec.AddTargets(HitResults, TargetActors);
		}

		// If we don't have an override level, use the default on the ability itself
		if (OverrideGameplayLevel == INDEX_NONE)
		{
			OverrideGameplayLevel = OverrideGameplayLevel = this->GetAbilityLevel(); //OwningASC->GetDefaultAbilityLevel();
		}

		// Build GameplayEffectSpecs for each applied effect
		for (const TSubclassOf<UGameplayEffect>& EffectClass : Container.TargetGameplayEffectClasses)
		{
			ReturnSpec.TargetGameplayEffectSpecs.Add(MakeOutgoingGameplayEffectSpec(EffectClass, OverrideGameplayLevel));
		}
	}
	return ReturnSpec;
}

FJWGameplayEffectContainerSpec UGA_AbilityBase::MakeEffectContainerSpec(FGameplayTag ContainerTag, const FGameplayEventData& EventData, int32 OverrideGameplayLevel)
{
	FJWGameplayEffectContainer* FoundContainer = EffectContainerMap.Find(ContainerTag);

	if (FoundContainer)
	{
		return MakeEffectContainerSpecFromContainer(*FoundContainer, EventData, OverrideGameplayLevel);
	}
	return FJWGameplayEffectContainerSpec();
}

TArray<FActiveGameplayEffectHandle> UGA_AbilityBase::ApplyEffectContainerSpec(const FJWGameplayEffectContainerSpec& ContainerSpec)
{
	TArray<FActiveGameplayEffectHandle> AllEffects;

	// Iterate list of effect specs and apply them to their target data
	for (const FGameplayEffectSpecHandle& SpecHandle : ContainerSpec.TargetGameplayEffectSpecs)
	{
		AllEffects.Append(K2_ApplyGameplayEffectSpecToTarget(SpecHandle, ContainerSpec.TargetData));
	}
	return AllEffects;
}

TArray<FActiveGameplayEffectHandle> UGA_AbilityBase::ApplyEffectContainer(FGameplayTag ContainerTag, const FGameplayEventData& EventData, int32 OverrideGameplayLevel)
{
	FJWGameplayEffectContainerSpec Spec = MakeEffectContainerSpec(ContainerTag, EventData, OverrideGameplayLevel);
	return ApplyEffectContainerSpec(Spec);
}
