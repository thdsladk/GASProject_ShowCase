// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TargetSystemComponent.h"
#include "FunctionLibrary/GASFunctionLibrary.h"
#include "CollisionShape.h"
#include "Physics/JWCollision.h"

#include "Character/CharacterBase.h"
#include "MotionWarpingComponent.h"

// Sets default values for this component's properties
UTargetSystemComponent::UTargetSystemComponent()
	:m_SearchRadius(500.f)
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}

void UTargetSystemComponent::EnableTargetSystem()
{
	// 타겟 시스템 활성화
	//TargetOn();
	GetWorld()->GetTimerManager().SetTimer(m_UpdateTimerHandle, this, &UTargetSystemComponent::UpdateTargetSystem, 1.f, true,0.f);
}


// Called when the game starts
void UTargetSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	//GetWorld()->GetTimerManager().SetTimer(m_UpdateTimerHandle,this,&UTargetSystemComponent::UpdateTargetSystem,1.f,false);
	
}

void UTargetSystemComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if(GetWorld()->GetTimerManager().IsTimerActive(m_UpdateTimerHandle) == true)
	{
		GetWorld()->GetTimerManager().ClearTimer(m_UpdateTimerHandle);
	}
}

void UTargetSystemComponent::UpdateTargetSystem()
{
	// 여기에서 타겟 시스템을 업데이트할 기능들을 확장

	if (m_TargetActor != nullptr)
	{
		// 타겟이 변경될 경우에 이전 타겟의 커스텀 뎁스는 해제되고 새로운 타겟은 설정이 된다.
		Cast<ACharacter>(m_TargetActor)->GetMesh()->SetRenderCustomDepth(false);
		TargetOn();
		USkeletalMeshComponent* SK = Cast<ACharacter>(m_TargetActor)->GetMesh();
		if (SK != nullptr)
		{
			SK->SetRenderCustomDepth(true);
			SK->SetRenderInDepthPass(true);
			SK->SetCustomDepthStencilValue(1);
		}

	}
	else
	{
		// 이전 타겟이 없으면 그냥 타겟 On
		TargetOn();
	}
}

bool UTargetSystemComponent::TargetOn()
{
	// (임시) 하나의 타겟만 생성하는 방식으로 임시로 만든것 

	FHitResult OutHitResult;
	bool bHit = UGASFunctionLibrary::CheckCollisionTrace_SweepSingleByChannel(
		GetOwner(),
		0.f,
		FCollisionShape::MakeSphere(m_SearchRadius),
		CChannel::JWPlayerAttack,
		OutHitResult,
		TEXT("TargetOn"));

	if (bHit == true)
	{
		if (m_TargetActor == nullptr)
		{
			m_TargetActor = (OutHitResult.GetActor());
		}
		else if (m_TargetActor != OutHitResult.GetActor())
		{
			m_TargetActor = (OutHitResult.GetActor());
		}
	}
	else
	{
	}

	return bHit;
}

