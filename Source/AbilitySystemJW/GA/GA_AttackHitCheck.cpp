// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/GA_AttackHitCheck.h"
#include "AbilitySystemJW.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GA/Task/AT_Trace.h"
#include "Tag/JWGameplayTag.h"
#include "Blueprint/UserWidget.h"
#include "UI/DamageFontWidget.h"
#include "Kismet/GameplayStatics.h"

//#include "GA/TargetActor/TA_Trace.h"
//#include "Gameframework/Character.h"
//#include "Attribute/CharacterAttributeSet.h"

UGA_AttackHitCheck::UGA_AttackHitCheck()
	:m_CurrentLevel(1.0f)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	m_DamageEffects.Add(JWTAG_EVENT_CHARACTER_LIGTHHIT, nullptr);
	m_DamageEffects.Add(JWTAG_EVENT_CHARACTER_HEAVYHIT, nullptr);
	m_DamageEffects.Add(JWTAG_EVENT_CHARACTER_FLOAT, nullptr);
	m_DamageEffects.Add(JWTAG_EVENT_CHARACTER_STUN, nullptr);
}

void UGA_AttackHitCheck::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	JWGAS_LOG(LogJWGAS, Log, TEXT("%s"), *TriggerEventData->EventTag.GetTagName().ToString());

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);


	m_CurrentLevel = TriggerEventData->EventMagnitude;
	// 새로 완전히 태그들을 대체하기 위해서 추가가 아니래 대입한다. 
	m_ReceivedTags = TriggerEventData->TargetTags;


	UAT_Trace* AttackTraceTask = UAT_Trace::CreateTask(this, m_TargetActorClass);
	AttackTraceTask->OnComplete.AddDynamic(this, &UGA_AttackHitCheck::OnTraceResultCallback);
	AttackTraceTask->ReadyForActivation();
}
/*
void UGA_AttackHitCheck::OnTraceResultCallback(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (UAbilitySystemBlueprintLibrary::TargetDataHasHitResult(TargetDataHandle, 0))
	{
		// HitResult가 있는 데이터 

		FHitResult HitResult = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0);
		JWGAS_LOG(LogJWGAS, Log, TEXT("Target %s Detected"), *(HitResult.GetActor()->GetName()));

		UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitResult.GetActor());
		if (SourceASC == nullptr || TargetASC == nullptr)
		{
			JWGAS_LOG(LogJWGAS, Error, TEXT("ASC not found!"));
			return;
		}

		const UCharacterAttributeSet* SourceAttribute = SourceASC->GetSet<UCharacterAttributeSet>();
		if (SourceAttribute == nullptr )
		{
			JWGAS_LOG(LogJWGAS, Error, TEXT("Attribute not found!"));
			return;
		}

		// (임시) 임시로 이벤트를 발생시키는중 .  
		FGameplayEventData PayloadData;
		PayloadData.EventMagnitude = 1.0f;
		PayloadData.Instigator = SourceASC->GetAvatarActor();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitResult.GetActor(), JWTAG_SHARED_EVENT_HITREACT, PayloadData);

		// Damage Effect Part
		FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackDamageEffect, m_CurrentLevel);
		if (EffectSpecHandle.IsValid())
		{	
			ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, EffectSpecHandle, TargetDataHandle);
		
			FGameplayEffectContextHandle CueContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(EffectSpecHandle);
			CueContextHandle.AddHitResult(HitResult);
			FGameplayCueParameters CueParam;
			CueParam.EffectContext = CueContextHandle;
		
			TargetASC->ExecuteGameplayCue(JWTAG_GAMEPLAYCUE_CHARACTER_ATTACKHIT, CueParam);
		}

		// Buff 적용  [ 콤보 데미지 증가용 ] 
		FGameplayEffectSpecHandle BuffEffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackBuffEffect);
		if (BuffEffectSpecHandle.IsValid())
		{
			ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffEffectSpecHandle);
		}
	}
	else if (UAbilitySystemBlueprintLibrary::TargetDataHasActor(TargetDataHandle, 0))
	{
		// HitResult가 없는 데이터 

		UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();

		FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(m_AttackDamageEffect, m_CurrentLevel);
		if (EffectSpecHandle.IsValid())
		{ 
			ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, EffectSpecHandle, TargetDataHandle);

			FGameplayEffectContextHandle CueContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(EffectSpecHandle);
			CueContextHandle.AddActors(TargetDataHandle.Data[0].Get()->GetActors(), false);
			FGameplayCueParameters CueParam;
			CueParam.EffectContext = CueContextHandle;

			SourceASC->ExecuteGameplayCue(JWTAG_GAMEPLAYCUE_CHARACTER_ATTACKHIT, CueParam);
		}
	}

	bool bReplicatedEndAbility = true;
	bool bWasCancelled = false;
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bReplicatedEndAbility, bWasCancelled);
}
*/

void UGA_AttackHitCheck::OnTraceResultCallback(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	if (SourceASC == nullptr) return;

	// HitResult가 있는 경우
	if (UAbilitySystemBlueprintLibrary::TargetDataHasHitResult(TargetDataHandle, 0))
	{
		FHitResult HitResult = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0);
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitResult.GetActor());
		if (TargetASC == nullptr) return;

		FGameplayEventData PayloadData;
		PayloadData.EventMagnitude = 1.0f;
		PayloadData.Instigator = SourceASC->GetAvatarActor();
		PayloadData.TargetTags = m_ReceivedTags; // 받은 태그 전달
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitResult.GetActor(), JWTAG_SHARED_EVENT_HITREACT, PayloadData);


		// Damage Effects 적용
		for (const FGameplayTag ReceivedTag : m_ReceivedTags)
		{
			if (m_DamageEffects.Contains(ReceivedTag) == true)
			{
				FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(*(m_DamageEffects.Find(ReceivedTag)), m_CurrentLevel);
				if (SpecHandle.IsValid())
				{
					ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle, TargetDataHandle);

					// Cue 실행
						FGameplayEffectContextHandle ContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(SpecHandle);
						ContextHandle.AddHitResult(HitResult);
						ContextHandle.AddActors(TargetDataHandle.Data[0].Get()->GetActors(), false);

						for (auto& CueTag : m_GameplayCues)
						{
							TargetASC->ExecuteGameplayCue(CueTag, FGameplayCueParameters(ContextHandle));
						}
				}
			}
		}

		// Buff Effects 적용
		for (auto& BuffClass : m_BuffEffects)
		{
			FGameplayEffectSpecHandle BuffSpecHandle = MakeOutgoingGameplayEffectSpec(BuffClass, m_CurrentLevel);
			if (BuffSpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, BuffSpecHandle);
			}
		}

		// Spawn DamageFont 
		{
			if (m_DamageFontClass != nullptr)
			{
				// Socket 오버헤드가 존재해야한다. 
				// 0번째 플레이어 컨트롤러에 붙이고 있다. 
				FVector HitPoint = HitResult.ImpactPoint;
				FVector2D HitPoint2D;
				//FVector OverHead = CastChecked<ACharacter>(HitResult.GetActor())->GetMesh()->GetSocketLocation(TEXT("OverHead"));
				if (UGameplayStatics::ProjectWorldToScreen(UGameplayStatics::GetPlayerController(GetWorld(), 0), HitPoint, HitPoint2D))
				{
					HitPoint2D.X += FMath::RandRange(-10.f, 10.f);
					HitPoint2D.Y += FMath::RandRange(-10.f, 10.f);

					UDamageFontWidget* DF = CreateWidget<UDamageFontWidget>(GetWorld(), m_DamageFontClass);
					if (DF != nullptr)
					{
						DF->SetPositionInViewport(HitPoint2D, true);
						DF->AddToViewport();
						DF->SetAbilitySystemComponent(HitResult.GetActor());


					}
				}
				// 필요하다면 위치나 데미지 값 전달
				// 예: 캐릭터 위치에 따라 화면 좌표 변환 후 표시

			}

		}


	}
	// Actor만 있는 경우
	else if (UAbilitySystemBlueprintLibrary::TargetDataHasActor(TargetDataHandle, 0))
	{
		for (const FGameplayTag ReceivedTag : m_ReceivedTags)
		{
			if (m_DamageEffects.Contains(ReceivedTag) == true)
			{
				FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(*(m_DamageEffects.Find(ReceivedTag)), m_CurrentLevel);
				if (SpecHandle.IsValid())
				{
					ApplyGameplayEffectSpecToTarget(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle, TargetDataHandle);

					FGameplayEffectContextHandle ContextHandle = UAbilitySystemBlueprintLibrary::GetEffectContext(SpecHandle);
					ContextHandle.AddActors(TargetDataHandle.Data[0]->GetActors(), false);

					for (auto& CueTag : m_GameplayCues)
					{
						SourceASC->ExecuteGameplayCue(CueTag, FGameplayCueParameters(ContextHandle));
					}
				}
			}
		}

	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}
