// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GA/GA_AbilityBase.h"
#include "GA_AttackHitCheck.generated.h"

class UGameplayEffect;
class ATA_Base;
class UUserWidget;
/**
 * 
 */
UCLASS()
class ABILITYSYSTEMJW_API UGA_AttackHitCheck : public UGA_AbilityBase
{
	GENERATED_BODY()
public:
	UGA_AttackHitCheck();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
protected:
	UFUNCTION()
	void OnTraceResultCallback(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	void ApplyAbilityTask();

protected:
	// 레벨 스케일링
	UPROPERTY(EditDefaultsOnly, Category = "Ability|Config")
	float m_CurrentLevel;
	
	FGameplayTagContainer m_ReceivedTags;

	UPROPERTY(EditDefaultsOnly, Category = "Ability|Effects", meta = (ToolTip = "ToTarget"))
	TSubclassOf<UGameplayEffect> m_DamageEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Ability|Effects", meta = (ToolTip = "ToTarget"))
	TMap<FGameplayTag,TSubclassOf<UGameplayEffect>> m_DamageBuffEffects;

	// 버프 효과들
	UPROPERTY(EditDefaultsOnly, Category = "Ability|Effects", meta = (ToolTip = "ToSelf"))
	TArray<TSubclassOf<UGameplayEffect>> m_BuffEffects;

	// 실행할 GameplayCue들
	UPROPERTY(EditDefaultsOnly, Category = "Ability|Cues")
	TMap<FGameplayTag, FGameplayTag> m_GameplayCues_Effect;

	UPROPERTY(EditDefaultsOnly, Category = "Ability|Cues")
	TMap<FGameplayTag, FGameplayTag> m_GameplayCues_Sound;

	UPROPERTY(EditAnywhere, Category = "Ability|TargetActor")
	TSubclassOf<ATA_Base> m_TargetActorClass;


	UPROPERTY(EditAnywhere, Category = "Widget")
	TSubclassOf<UUserWidget> m_DamageFontClass;



};


// ---------------------------------------------------------------------//
class UAT_WeaponCollision;

UENUM()
enum class EHitCheckMode : uint8
{
	Instant UMETA(DisplayName = "Instant"),
	Continuous UMETA(DisplayName = "Continuous")
};

UCLASS()
class ABILITYSYSTEMJW_API UGA_HitCheckBase : public UGA_AbilityBase
{
	GENERATED_BODY()
public:
	UGA_HitCheckBase();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnTargetDataReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	// 지속형(WeaponCollision)에서만 쓰는 종료 콜백
	UFUNCTION()
	void OnCollisionTaskComplete(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

private:
	// TargetDataHandle 하나에서 나온 "타겟 하나"를 실제로 처리하는 유일한 경로
	void ProcessTargetEntry(AActor* Target, const FHitResult* OptionalHit);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "HitCheck|Mode")
	EHitCheckMode m_Mode = EHitCheckMode::Instant;			// Trace(단발) / WeaponCollision(지속)

	UPROPERTY(EditAnywhere, Category = "HitCheck|Targeting")
	TSubclassOf<ATA_Base> m_TargetActorClass;

	UPROPERTY(EditAnywhere, Category = "HitCheck|Targeting", meta = (EditCondition = "m_Mode == EHitCheckMode::Continuous"))
	FGameplayTag m_EndTag;

	// 히트타입별 적용 GE 목록. Key: TriggerEventData->TargetTags에 실려오는 히트타입 태그
	UPROPERTY(EditDefaultsOnly, Category = "HitCheck|Effects")
	TMap<FGameplayTag, FJWGameplayEffectContainer> m_HitEffectContainers;

	UPROPERTY(EditDefaultsOnly, Category = "HitCheck|Config")
	FGameplayTag m_HitReactEventTag; // 기본값 JWTAG_SHARED_EVENT_HITREACT

protected:
	float m_CurrentLevel = 1.0f;
	FGameplayTagContainer m_ReceivedTags;

	TWeakObjectPtr<UAT_WeaponCollision> m_WeaponCollisionTask;
	TSet<TWeakObjectPtr<AActor>> m_AlreadyHitActors;

};