// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetActor/TA_Base.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Attribute/CharacterAttributeSet.h"
#include "Attribute/CharacterSkillAttributeSet.h"
//#include "Attribute/WeaponAttributeSet.h"
//#include "DrawDebugHelpers.h"
#include "Interface/CollisionTeamInterface.h"
#include "FunctionLibrary/JWFunctionLibrary.h"
#include "Components/TargetSystemComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Actor/AOEBase.h"
#include "Components/DecalComponent.h"


#include "GameFramework/Character.h"

ATA_Base::ATA_Base() :
	m_ConfirmationType(EGameplayTargetingConfirmation::Instant),
	m_CollisionChannel(ECollisionChannel::ECC_Visibility),
	m_bIgnoreSelf(false)
{
}

void ATA_Base::StartTargeting(UGameplayAbility* Ability)
{
	Super::StartTargeting(Ability);
	SourceActor = Ability->GetCurrentActorInfo()->AvatarActor.Get();

	if (m_ConfirmationType == EGameplayTargetingConfirmation::UserConfirmed)
	{
		BindToConfirmCancelInputs();
	}

	UTargetSystemComponent* TSC = SourceActor->GetComponentByClass<UTargetSystemComponent>();
	if (TSC != nullptr)
	{
		m_TargetData = TSC->GetCurrentTargetData();
	}


	// Calculate Part
	CalculateTargetAttributeType();
	CalculateStartLocation();
	CalculateTargetCollisionType();

	if (m_WorldRecticleClass != nullptr)
	{
		// World Recticle Section
		m_WorldRecticle = GetWorld()->SpawnActorDeferred<AAOEBase>(m_WorldRecticleClass, FTransform::Identity, SourceActor, CastChecked<APawn>(SourceActor), ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		m_WorldRecticle->SetScope(m_Range);
		FVector SpawnLocation = SourceActor->GetActorLocation();// +SourceActor->GetActorForwardVector();
		FTransform SpawnTransform(SourceActor->GetActorRotation(), SpawnLocation);
		m_WorldRecticle->FinishSpawning(SpawnTransform);
	}


	if (m_ScopeRecticleClass != nullptr)
	{
		// Scope Recticle Section
		m_ScopeRecticle = GetWorld()->SpawnActorDeferred<AAOEBase>(m_ScopeRecticleClass, FTransform::Identity, SourceActor, CastChecked<APawn>(SourceActor), ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		m_ScopeRecticle->GetDecal()->DecalSize = FVector(100.f, m_Range, m_Range);
		//m_ScopeRecticle->SetScope(m_Range); // ScopeRecticle은 설정 안해줘도 될듯하긴하지만 나중을 위해서 ...
		FVector SpawnLocation = SourceActor->GetActorLocation();
		FTransform SpawnTransform(SourceActor->GetActorRotation(), SpawnLocation);
		m_ScopeRecticle->FinishSpawning(SpawnTransform);
	}

	
}

void ATA_Base::ConfirmTargeting()
{
	// 	외부에서 AbilitySystemComponent->LocalInputConfirm() 를 통해서 
// 사용할려면 override로 기능을 재정의 해서 사용해야한다.  
	switch (m_ConfirmationType)
	{
		case EGameplayTargetingConfirmation::Instant:
		{
			ConfirmTargetingAndContinue();
			if (bDestroyOnConfirmation == true)
			{
				Destroy();
			}
			break;
		}
		case EGameplayTargetingConfirmation::UserConfirmed:
		{
			if (m_WorldRecticle != nullptr)
			{
				if (m_WorldRecticle->GetDecalColor() == 1U)
				{
					m_SuccessTargeting = false;
				}

			}
			ConfirmTargetingAndContinue();
			break;
		}

		case EGameplayTargetingConfirmation::Custom:
		{
			//ToDo 
			break;
		}
		case EGameplayTargetingConfirmation::CustomMulti:
		{
			//ToDo
			break;
		}
	}
}

void ATA_Base::ConfirmTargetingAndContinue()
{
	// 호출하게 되면 충돌이 일어 날 수 있다. 커스텀 타겟데이터를 만들때는 안해준다.  
	//Super::ConfirmTargetingAndContinue();

		// 월드 레티클 제거.
	if (m_WorldRecticle != nullptr)
	{
		m_WorldRecticle->Destroy();
		m_WorldRecticle = nullptr;
	}

	if(m_ScopeRecticle != nullptr)
	{
		m_ScopeRecticle->Destroy();
		m_ScopeRecticle = nullptr;
	}

	// 실패
	if (m_SuccessTargeting == false)
	{
		TargetDataReadyDelegate.Broadcast(FGameplayAbilityTargetDataHandle());
		return;
	}
	
	UTargetSystemComponent* TSC = SourceActor->GetComponentByClass<UTargetSystemComponent>();
	if (TSC != nullptr)
	{
		TSC->AddTargetActor(this);
	}
	

	MakeCollisionShape();


	FGameplayAbilityTargetDataHandle DataHandle = MakeTargetData();
	TargetDataReadyDelegate.Broadcast(DataHandle);
}


FGameplayAbilityTargetDataHandle ATA_Base::MakeTargetData() const
{
	FGameplayAbilityTargetDataHandle Handle;
	return Handle;
}

FGameplayAbilityTargetDataHandle ATA_Base::MakeTargetData(const FHitResult& HitResult) const
{
	FGameplayAbilityTargetDataHandle Handle;
	return Handle;
}

void ATA_Base::MakeCollisionShape()
{
	m_TargetData.CollisionShape.MakeCollisionShape();
}

void ATA_Base::CalculateTargetAttributeType()
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	if (ASC != nullptr)
	{
		switch (m_AtrributeSetType)
		{
			case EAttributeSetType::Character:
			{
				const UCharacterAttributeSet* AttributeSet = ASC->GetSet<UCharacterAttributeSet>();
				if (AttributeSet != nullptr)
				{
					m_Range = AttributeSet->GetAttackRange();
					//(임시) 반경으로 도형별로 크기를 정하기는 애매한거같고 모양별로 크기를 가지도록 하는게 더 좋을거같다.
					m_TargetData.CollisionShape.ShapeExtent.X = AttributeSet->GetAttackRadius();
					m_TargetData.CollisionShape.ShapeExtent.Y = AttributeSet->GetAttackRadius();
					m_TargetData.CollisionShape.ShapeExtent.Z = AttributeSet->GetAttackRadius();
				}
				break;
			}
			case EAttributeSetType::CharacterSkill:
			{
				const UCharacterSkillAttributeSet* AttributeSet = ASC->GetSet<UCharacterSkillAttributeSet>();
				if (AttributeSet != nullptr)
				{
					m_Range = AttributeSet->GetSkillRange();
					//(임시) 반경으로 도형별로 크기를 정하기는 애매한거같고 모양별로 크기를 가지도록 하는게 더 좋을거같다.
					m_TargetData.CollisionShape.ShapeExtent.X = AttributeSet->GetSkillRadius();
					m_TargetData.CollisionShape.ShapeExtent.Y = AttributeSet->GetSkillRadius();
					m_TargetData.CollisionShape.ShapeExtent.Z = AttributeSet->GetSkillRadius();
				}
				break;
			}
			case EAttributeSetType::Weapon:
			{
				// To Do
				break;
			}
			default:
			{
				break;
			}
		}

	}
}

void ATA_Base::CalculateStartLocation()
{
	if (SourceActor == nullptr)return;

	// 공통으로 마우스 위치를 바라보도록 설정.
	FVector DestLocation = UJWFunctionLibrary::ComputePositionFromMouse(SourceActor);
	FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(SourceActor->GetActorLocation(), DestLocation);

	switch (m_TargetData.TargetStartPointType)
	{
		case ETargetStartPointType::WeaponSocket:
		{
			// (임시) 아직 보류 캐릭터 위치로 쓰고있자 : 웨폰이 두개일수도 있으니까 서브 웨폰 , 메인 웨폰을 나눠야 할수도 있고 아직 무기 체계가 정립되지 않았다. 
			this->StartLocation.LocationType = EGameplayAbilityTargetingLocationType::SocketTransform;
			this->StartLocation.LiteralTransform = FTransform(LookAtRotation, SourceActor->GetActorLocation());
			break;
		}
		case ETargetStartPointType::Cursor:
		{
			// 캐릭터를 바라보도록 설정.
			this->StartLocation.LocationType = EGameplayAbilityTargetingLocationType::LiteralTransform;
			this->StartLocation.LiteralTransform = FTransform(LookAtRotation.GetInverse(), DestLocation);
			break;
		}
		case ETargetStartPointType::End:
		{
			break;
		}
		case ETargetStartPointType::Character:
		default:
		{
			this->StartLocation.LocationType = EGameplayAbilityTargetingLocationType::ActorTransform;
			this->StartLocation.LiteralTransform = FTransform(LookAtRotation, SourceActor->GetActorLocation());
			break;
		}

	}
}

void ATA_Base::CalculateTargetCollisionType()
{
	ICollisionTeamInterface* CTI = CastChecked<ICollisionTeamInterface>(SourceActor);
	if (CTI == nullptr) return;

	switch (m_TargetData.TargetType)
	{
		case ETargetType::Self:
		{
			m_CollisionChannel = CTI->GetFriendlyCollisionTeambyChannel();
			m_bIgnoreSelf = false;
			break;
		}
		case ETargetType::Friendly:
		{
			m_CollisionChannel = CTI->GetFriendlyCollisionTeambyChannel();
			m_bIgnoreSelf = true;
			break;
		}
		case ETargetType::Hostile:
		{
			m_CollisionChannel = CTI->GetHostileCollisionTeambyChannel();
			m_bIgnoreSelf = true;
			break;
		}
		case ETargetType::Natural:
		{
			m_CollisionChannel = CTI->GetNeutralCollisionTeambyChannel();
			m_bIgnoreSelf = true;
			break;
		}
		default:
		{
			m_CollisionChannel = CTI->GetHostileCollisionTeambyChannel();
			m_bIgnoreSelf = true;
			break;
		}

	}

}