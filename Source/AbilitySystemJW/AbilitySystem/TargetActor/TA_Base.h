// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "Header/GlobalEnum.h"
#include "Header/GASStructTypes.h"
#include "TA_Base.generated.h"

class AAOEBase;
/**
 *   타게팅을 할때 타겟액터에게 필요한 변수들
 *	1. 시작 위치 : 어느 지점에서 타게팅을 시작할지 ( 캐릭터 위치 , 소캣 위치 , 마우스 위치 등등 )
 *	2. 시작 방향 : 어느 방향으로 타게팅을 시작할지 ( 캐릭터 방향 , 소캣 방향 , 캐릭터에서 마우스 위치를 통한 바라보는 방향 )
 *	3. 충돌 채널 : 타게팅을 할 채널( 적,아군,월드 등등) 선택
 *  4. 거리 : 타게팅의 최대 범위
 *  5. 반경 : 타게팅의 범위 ( 선형 , 원형 , 사각형 등등 모양과 크기 둘다 있으면 좋다 . )
 *
 */

UCLASS()
class ABILITYSYSTEMJW_API ATA_Base : public AGameplayAbilityTargetActor
{
	GENERATED_BODY()
public:
	ATA_Base();

	virtual void StartTargeting(UGameplayAbility* Ability) override;
	virtual void ConfirmTargeting() override;
	virtual void ConfirmTargetingAndContinue() override;
public:
	TEnumAsByte<EGameplayTargetingConfirmation::Type> GetConfirmationType() const { return m_ConfirmationType; }
	void SetConfirmationType(TEnumAsByte<EGameplayTargetingConfirmation::Type> InConfirmationType) { m_ConfirmationType = InConfirmationType; }

protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const;
	virtual FGameplayAbilityTargetDataHandle MakeTargetData(const FHitResult& HitResult) const;
	void MakeCollisionShape();

protected:
	void CalculateTargetAttributeType();
	void CalculateStartLocation();
	void CalculateTargetCollisionType();

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldRecticle", meta = (ExposeOnSpawn = "true", AllowPrivateAccess = "true"))
	TSubclassOf<AAOEBase> m_WorldRecticleClass;
	TObjectPtr<AAOEBase> m_WorldRecticle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WorldRecticle", meta = (ExposeOnSpawn = "true", AllowPrivateAccess = "true"))
	TSubclassOf<AAOEBase> m_ScopeRecticleClass;
	TObjectPtr<AAOEBase> m_ScopeRecticle;

	TEnumAsByte<EGameplayTargetingConfirmation::Type> m_ConfirmationType;
	
protected:
	ECollisionChannel m_CollisionChannel;
	uint8 m_bIgnoreSelf : 1;

	float m_Range;
	bool m_SuccessTargeting = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTargetData m_TargetData;

protected:
	UPROPERTY(EditAnywhere, Category = "AttributeSetType")
	EAttributeSetType m_AtrributeSetType;

};
