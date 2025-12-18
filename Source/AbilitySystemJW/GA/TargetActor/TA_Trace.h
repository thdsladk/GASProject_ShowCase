// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
//#include "CollisionShape.h"
#include "Header/CollisionStructTypes.h"
#include "TA_Trace.generated.h"
/**
 *	StartTargeting : 타게팅 시작
 *	ConfirmTargetingAndContinue : 타게팅을 확정하고 이후 남은 프로세스 시작 
 *	ConfirmTargeting : 태스크 실행없이 타게팅만 확정 
 *	CancelTargeting : 타게팅 취소 
 * 
 */
UCLASS()
class ABILITYSYSTEMJW_API ATA_Trace : public AGameplayAbilityTargetActor
{
	GENERATED_BODY()
public:
	ATA_Trace();

	virtual void StartTargeting(UGameplayAbility* Ability) override;											
	virtual void ConfirmTargetingAndContinue() override;														
	void SetShowDebug(bool InShowDebug) { m_bShowDebug = InShowDebug; } 
	//FORCEINLINE void ChangeShape(ECollisionShapeType CollisionShape) { m_CollisionShape = m_CollisionShape; }

protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const;
	void MakeCollisionShape();

	uint8 m_bShowDebug :1;

	UPROPERTY(EditAnywhere, Category = "Collision")
	FJWCollisionShape m_CollisionShape;

};
