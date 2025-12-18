// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/GASNPCharacter.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayAbilitySpec.h"
#include "Abilities/GameplayAbility.h"

#include "Attribute/CharacterAttributeSet.h"
#include "CharacterComponents/GASAIController.h"
#include "Data/DA_StartupNPCharacter.h"
#include "CharacterComponents/PawnCombatComponent.h"
#include "Components/TargetSystemComponent.h"
#include "UI/GASWidgetComponent.h"
//#include "MotionWarpingComponent.h"


AGASNPCharacter::AGASNPCharacter()
{
	AIControllerClass = AGASAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 180.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 300.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 1000.f;

	
	
	m_AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	m_AttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>(TEXT("AttributeSet"));


#pragma region Widget Setting

	m_GaugeBar = CreateDefaultSubobject<UGASWidgetComponent>(TEXT("Widget"));
	m_GaugeBar->SetupAttachment(GetMesh());
	m_GaugeBar->SetRelativeLocation(FVector(0.0f, 0.0f, 240.0f));
	static ConstructorHelpers::FClassFinder<UUserWidget> HpBarWidgetRef(TEXT("/Game/JWProject/UI/WBP_GaugeBar.WBP_GaugeBar_C"));
	if (HpBarWidgetRef.Class)
	{
		m_GaugeBar->SetWidgetClass(HpBarWidgetRef.Class);
		m_GaugeBar->SetWidgetSpace(EWidgetSpace::Screen); 
		m_GaugeBar->SetDrawSize(FVector2D(100.0f, 20.f));
		m_GaugeBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

#pragma endregion


	m_Level = 1;

	m_PawnCombatComponent = CreateDefaultSubobject<UPawnCombatComponent>(TEXT("PawnCombatComponent"));
	m_TargetSystemComponent = CreateDefaultSubobject<UTargetSystemComponent>(TEXT("TargetSystemComponent"));

}

UAbilitySystemComponent* AGASNPCharacter::GetAbilitySystemComponent() const
{
	return m_AbilitySystemComponent;
}

void AGASNPCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	m_AbilitySystemComponent->InitAbilityActorInfo(this, this);
	m_AttributeSet->OnOutOfHealth.AddDynamic(this, &AGASNPCharacter::OnOutOfHealth);

	if(m_AbilitySystemComponent != nullptr )
	{
		if (UDA_StartupNPCharacter* StartupData = m_StartupNPCharacterData.LoadSynchronous())
		{
			// Start Ability Setting
			for(const auto& StartAbility : StartupData->StartAbilities)
			{
				FGameplayAbilitySpec StartSpec(StartAbility);
				m_AbilitySystemComponent->GiveAbility(StartSpec);
			}

			// Passive Ability Setting		
			for (const auto& PassiveAbility : StartupData->PassiveAbilities)
			{
				FGameplayAbilitySpec PassiveSpec(PassiveAbility);
				m_AbilitySystemComponent->GiveAbility(PassiveAbility);
			}

			// Play Effect
			if (StartupData->StartupEffects.IsEmpty() == false)
			{
				for (const auto& StartupEffect : StartupData->StartupEffects)
				{
					UGameplayEffect* EffectCDO = StartupEffect->GetDefaultObject<UGameplayEffect>();
					m_AbilitySystemComponent->ApplyGameplayEffectToSelf(EffectCDO, m_Level, m_AbilitySystemComponent->MakeEffectContext());
				}
			}
		}
	}


	FGameplayEffectContextHandle EffectContextHandle = m_AbilitySystemComponent->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle EffectSpecHandle = m_AbilitySystemComponent->MakeOutgoingSpec(m_InitStatEffect, m_Level, EffectContextHandle);
	if (EffectSpecHandle.IsValid())
	{
		m_AbilitySystemComponent->BP_ApplyGameplayEffectSpecToSelf(EffectSpecHandle);
	}
}

void AGASNPCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (m_AbilitySystemComponent != nullptr)
	{
		if (m_StartupNPCharacterData.IsValid() == true)
		{
			for (const auto& PassiveAbility : m_StartupNPCharacterData.Get()->PassiveAbilities)
			{
				m_AbilitySystemComponent->TryActivateAbilityByClass(PassiveAbility);
			}
		}

	}
	// NPC는 아직 보류라서 주석 처리.
	//m_TargetSystemComponent->EnableTargetSystem();
}

void AGASNPCharacter::OnOutOfHealth()
{
	SetDead();
}

void AGASNPCharacter::TryActivateAbility_Tag(FGameplayTag Tag)
{
	if (m_AbilitySystemComponent != nullptr)
	{

		// 태그 컨테이너 생성
		FGameplayTagContainer TagContainer;
		TagContainer.AddTag(Tag);

		// 어빌리티 시스템에 태그가 있는지 확인은 하지 말고 Default Ability Tag를 통해서 해야하니까 
		// 바로 실행해서 맞는 어빌리티를 실행하도록 하자 
		// HasMatchingGameplayTag는 이미 활성화 된 태그를 기준으로 실행시키는 방식이다. 
		//if (m_AbilitySystemComponent->HasMatchingGameplayTag(Tag))
		{
			// 태그로 어빌리티 실행 시도
			m_AbilitySystemComponent->TryActivateAbilitiesByTag(TagContainer);
		}

	}

}

void AGASNPCharacter::TryActivateAbility_Class(TSubclassOf<UGameplayAbility> AbilityClass)
{
	if (m_AbilitySystemComponent != nullptr)
	{
		for (const FGameplayAbilitySpec& Spec : m_AbilitySystemComponent->GetActivatableAbilities())
		{
			if (AbilityClass && Spec.Ability.GetClass() == AbilityClass)
			{
				m_AbilitySystemComponent->TryActivateAbilityByClass(AbilityClass);
			}
		}
	}
}
