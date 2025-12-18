// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/GASPlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "Player/JWGASPlayerState.h"
#include "UI/GASWidgetComponent.h"
#include "Attribute/CharacterAttributeSet.h"
#include "Data/DA_StartupCharacter.h"
#include "Interface/PlayerControllerInterface.h"
#include "CharacterComponents/PlayerCombatComponent.h"
#include "Components/TargetSystemComponent.h"
#include "Items/Weapon/GASWeaponBase.h"

#include "Tag\JWGameplayTag.h"

//#include "AbilitySystemJW.h"
//#include "MotionWarpingComponent.h"
//#include "Character\GASPlayerController.h"

AGASPlayerCharacter::AGASPlayerCharacter()
{
	m_AbilitySystemComponent = nullptr;

#pragma region Widget Setting

	m_GaugeBar = CreateDefaultSubobject<UGASWidgetComponent>(TEXT("GaugeWidget"));
	m_GaugeBar->SetupAttachment(GetMesh());
	m_GaugeBar->SetRelativeLocation(FVector(0.0f, 0.0f, 240.0f)); //280.f
	static ConstructorHelpers::FClassFinder<UUserWidget> HpBarWidgetRef(TEXT("/Game/JWProject/UI/WBP_GaugeBar.WBP_GaugeBar_C"));
	if (HpBarWidgetRef.Class)
	{
		m_GaugeBar->SetWidgetClass(HpBarWidgetRef.Class);
		m_GaugeBar->SetWidgetSpace(EWidgetSpace::Screen);
		// 세팅을 강제 하기도 하지만 블루프린트에서 세팅해주는게 나을 것같다. 
		m_GaugeBar->SetDrawSize(FVector2D(100.0f, 20.f));
		m_GaugeBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}


	m_RangeGaugeBar = CreateDefaultSubobject<UGASWidgetComponent>(TEXT("RangeGaugeWidget"));
	m_RangeGaugeBar->SetupAttachment(GetMesh());
	m_RangeGaugeBar->SetRelativeLocation(FVector(0.0f, 0.0f, 280.0f)); //280.f
	static ConstructorHelpers::FClassFinder<UUserWidget> RangeBarWidgetRef(TEXT("/Game/JWProject/UI/WBP_ArrowBar.WBP_ArrowBar_C")); 
	if (RangeBarWidgetRef.Class)
	{
		m_RangeGaugeBar->SetWidgetClass(RangeBarWidgetRef.Class);
		m_RangeGaugeBar->SetWidgetSpace(EWidgetSpace::Screen);
		// 세팅을 강제 하기도 하지만 블루프린트에서 세팅해주는게 나을 것같다. 
		m_RangeGaugeBar->SetDrawSize(FVector2D(100.0f, 20.f));
		m_RangeGaugeBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		m_RangeGaugeBar->SetVisibility(false);
	}



#pragma endregion
	

	// 소켓이름들 정의
	m_EquipmentSocketNames.Add(EEquipmentSocketName::HeadSocket, FName("HeadSocket"));
	m_EquipmentSocketNames.Add(EEquipmentSocketName::WeaponSocketL, FName("WeaponSocketL"));
	m_EquipmentSocketNames.Add(EEquipmentSocketName::ChestSocket, FName("ChestSocket"));
	m_EquipmentSocketNames.Add(EEquipmentSocketName::WeaponSocketR, FName("WeaponSocketR"));
	m_EquipmentSocketNames.Add(EEquipmentSocketName::FootSocketL, FName("FootSocketL"));
	m_EquipmentSocketNames.Add(EEquipmentSocketName::FootSocketR, FName("FootSocketR"));

	m_EquipmentBackSocketNames.Add(EEquipmentType::Sword, FName("BackSocket_Sword"));
	m_EquipmentBackSocketNames.Add(EEquipmentType::Shield, FName("BackSocket_Shield"));
	m_EquipmentBackSocketNames.Add(EEquipmentType::Bow, FName("BackSocket_Bow"));
	m_EquipmentBackSocketNames.Add(EEquipmentType::DualBladeL, FName("BackSocket_DualBladeL"));
	m_EquipmentBackSocketNames.Add(EEquipmentType::DualBladeR, FName("BackSocket_DualBladeR"));



	for(int32 i = 0; i < int32(EInputAbilityID::End); i++)
	{
		m_StartInputAbilities.Add(EInputAbilityID(i), TSubclassOf<UGameplayAbility>(nullptr));
	}

	m_bDoubleTab = false;
	m_DoubleTabLimit = 0.5f;
	m_preDirection = FVector2D::ZeroVector;
	
	m_PlayerCombatComponent = CreateDefaultSubobject<UPlayerCombatComponent>(TEXT("PlayerCombatComponent"));
	m_TargetSystemComponent = CreateDefaultSubobject<UTargetSystemComponent>(TEXT("TargetSystemComponent"));

	//static ConstructorHelpers::FObjectFinder<USkeletalMesh> WeaponMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/InfinityBladeWeapons/Weapons/Blunt/Blunt_Hellhammer/SK_Blunt_HellHammer.SK_Blunt_HellHammer'"));
	//if (WeaponMeshRef.Object)
	//{
	//	WeaponMesh = WeaponMeshRef.Object;
	//}
	//
	//WeaponRange = 75.f;
	//WeaponAttackRate = 100.0f;
	//
	//static ConstructorHelpers::FObjectFinder<UAnimMontage> SKillActionMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/ArenaBattleGAS/Animation/AM_SkillAttack.AM_SkillAttack'"));
	//if (SKillActionMontageRef.Object)
	//{
	//	SkillActionMontage = SKillActionMontageRef.Object;
	//}
}

UAbilitySystemComponent* AGASPlayerCharacter::GetAbilitySystemComponent() const
{
	return m_AbilitySystemComponent;
}

void AGASPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	AJWGASPlayerState* GASPS = GetPlayerState<AJWGASPlayerState>();
	if (GASPS != nullptr)
	{
		m_AbilitySystemComponent = GASPS->GetAbilitySystemComponent();
		
		if(m_AbilitySystemComponent != nullptr)
		{

			m_AbilitySystemComponent->InitAbilityActorInfo(GASPS, this);

			//m_AbilitySystemComponent->GenericGameplayEventCallbacks.FindOrAdd(ABTAG_EVENT_CHARACTER_WEAPONEQUIP).AddUObject(this, &AABGASCharacterPlayer::EquipWeapon);
			//m_AbilitySystemComponent->GenericGameplayEventCallbacks.FindOrAdd(ABTAG_EVENT_CHARACTER_WEAPONUNEQUIP).AddUObject(this, &AABGASCharacterPlayer::UnequipWeapon);

			const UCharacterAttributeSet* CurrentAttributeSet = m_AbilitySystemComponent->GetSet<UCharacterAttributeSet>();
			if (CurrentAttributeSet != nullptr)
			{
				CurrentAttributeSet->OnOutOfHealth.AddDynamic(this, &ThisClass::OnOutOfHealth);
			}

			// 에셋데이터를 받아와서 세팅해주는 방식 
			if (UDA_StartupCharacter* StartupData = m_StartupCharacterData.LoadSynchronous())
			{
				// Ability Setting
				m_StartAbilities = StartupData->StartAbilities;
				m_StartInputAbilities = StartupData->StartInputAbilities;
				m_PassiveAbilities = StartupData->PassiveAbilities;
				m_SkillAbilityClass = StartupData->SkillAbilityClass;
				m_StartupEffects = StartupData->StartupEffects;
			}

			for (const auto& StartAbility : m_StartAbilities)
			{
				FGameplayAbilitySpec StartSpec(StartAbility);
				m_AbilitySystemComponent->GiveAbility(StartSpec);
			}

			for (const auto& StartInputAbility : m_StartInputAbilities)
			{
				FGameplayAbilitySpec StartSpec(StartInputAbility.Value);
				StartSpec.InputID = int32(StartInputAbility.Key);
				m_AbilitySystemComponent->GiveAbility(StartSpec);
			}


			APlayerController* PlayerController = CastChecked<APlayerController>(NewController);
			PlayerController->ConsoleCommand(TEXT("showdebug abilitysystem"));



			// Passive Ability Setting		
			for (const auto& PassiveAbility : m_PassiveAbilities)
			{
				FGameplayAbilitySpec PassiveSpec(PassiveAbility);
				m_AbilitySystemComponent->GiveAbility(PassiveAbility);
			}

			// Play Effect
			if (m_StartupEffects.IsEmpty() == false)
			{
				for (const auto& StartupEffect : m_StartupEffects)
				{
					UGameplayEffect* EffectCDO =  StartupEffect->GetDefaultObject<UGameplayEffect>();
					m_AbilitySystemComponent->ApplyGameplayEffectToSelf(EffectCDO,1.f, m_AbilitySystemComponent->MakeEffectContext());
				}
			}


			// Initialize Passive Tag
			{
				m_AbilitySystemComponent->AddLooseGameplayTag(JWTAG_PLAYER_IDLE);

			}



		}
	}
}

#pragma region Movement Interface
void AGASPlayerCharacter::ShoulderMove(const FVector2D& Value)
{
	Super::ShoulderMove(Value);
	if(m_AbilitySystemComponent->HasMatchingGameplayTag(JWTAG_CHARACTER_ISMOVE) == false)
		m_AbilitySystemComponent->AddLooseGameplayTag(JWTAG_CHARACTER_ISMOVE);
}

void AGASPlayerCharacter::ShoulderLook(const FVector2D& Value)
{
	Super::ShoulderLook(Value);

}

void AGASPlayerCharacter::QuaterMove(FVector2D Value)
{
	Super::QuaterMove(Value);
	if (m_AbilitySystemComponent->HasMatchingGameplayTag(JWTAG_CHARACTER_ISMOVE) == false)
		m_AbilitySystemComponent->AddLooseGameplayTag(JWTAG_CHARACTER_ISMOVE);
}
void AGASPlayerCharacter::ReleaseMove(const FVector2D Value)
{
	Super::ReleaseMove(Value);
	if (m_AbilitySystemComponent->HasMatchingGameplayTag(JWTAG_CHARACTER_ISMOVE) == true)
		m_AbilitySystemComponent->RemoveLooseGameplayTag(JWTAG_CHARACTER_ISMOVE);
}
#pragma endregion

void AGASPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AGASPlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

}

void AGASPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (m_AbilitySystemComponent != nullptr)
	{
		for (const auto& PassiveAbility : m_PassiveAbilities)
		{
			m_AbilitySystemComponent->TryActivateAbilityByClass(PassiveAbility);
		}
	}

	// Play TargetSystem 
	m_TargetSystemComponent->EnableTargetSystem();
}

void AGASPlayerCharacter::GASInputPressed(int32 InputID)
{
	FGameplayAbilitySpec* Spec = m_AbilitySystemComponent->FindAbilitySpecFromInputID(InputID);
	if (Spec != nullptr)
	{
		Spec->InputPressed = true;
		if (Spec->IsActive() == true)
		{
			m_AbilitySystemComponent->AbilitySpecInputPressed(*Spec);
		}
		else
		{
			m_AbilitySystemComponent->TryActivateAbility(Spec->Handle);
		}
	}
}

void AGASPlayerCharacter::GASInputReleased(int32 InputID)
{
	FGameplayAbilitySpec* Spec = m_AbilitySystemComponent->FindAbilitySpecFromInputID(InputID);
	if (Spec != nullptr)
	{
		Spec->InputPressed = false;
		if (Spec->IsActive() == true)
		{
			m_AbilitySystemComponent->AbilitySpecInputReleased(*Spec);
		}
	}
}

void AGASPlayerCharacter::GASInputQuateMove(const FVector2D& Value, int32 InputID)
{
	if (Value.IsNearlyZero() == true)
		return;

	// 첫번째 탭 일 때
	if (m_bDoubleTab == false)
	{
		m_preDirection = Value.GetSafeNormal();
		m_bDoubleTab = true;

		// 시간안에 두번째 탭이 안들어오면 false로 변경
		GetWorld()->GetTimerManager().SetTimer(m_DoubleTabTimer, [&]()
			{
				m_bDoubleTab = false;
				m_preDirection = FVector2D::ZeroVector;
			}, m_DoubleTabLimit, false);
		
	}
	// 두번째 탭 일 때 
	else 
	{
		// 시간안에 들어오면 타이머 클리어 해줘야한다. 
		GetWorld()->GetTimerManager().ClearTimer(m_DoubleTabTimer);
		m_bDoubleTab = false;

		FVector2D CurrentDirection = Value.GetSafeNormal();
		if ((CurrentDirection - m_preDirection).IsNearlyZero() == true)
		{
			FGameplayAbilitySpec* Spec = m_AbilitySystemComponent->FindAbilitySpecFromInputID(InputID);
			if (Spec != nullptr)
			{
				Spec->InputPressed = true;
				if (Spec->IsActive() == true)
				{
					m_AbilitySystemComponent->AbilitySpecInputPressed(*Spec);
				}
				else
				{
					m_AbilitySystemComponent->TryActivateAbility(Spec->Handle);
				}
			}
		}

	}

}

void AGASPlayerCharacter::OnOutOfHealth()
{
	SetDead();
}

#pragma region Equipment Interface
void AGASPlayerCharacter::Equip(EEquipmentSocketName SocketName, EEquipmentType Type)
{
	ECombatMode CurrentCombatMode = ECombatMode(CastChecked<IPlayerControllerInterface>(GetController())->GetCombatMode());
	FString TargetSocket = m_EquipmentSocketNames[SocketName].ToString();

	// (임시) 하드코딩으로 되어 있어서 수정이 필요하다 . 
	if (CurrentCombatMode == ECombatMode::IdleMode)
	{
		TargetSocket += FString(TEXT("_Idle"));
		// (임시) 비무장은 장비 기능이 아직 없어서 패스하도록 한다. 
		return;
	}
	else if (CurrentCombatMode == ECombatMode::MeleeMode)
	{
		TargetSocket += FString(TEXT("_Melee"));
		if(SocketName == EEquipmentSocketName::WeaponSocketR)
		{
			Type = EEquipmentType::Sword;		
		}
		else if (SocketName == EEquipmentSocketName::WeaponSocketL)
		{
			Type = EEquipmentType::Shield;
		}
	}
	else if (CurrentCombatMode == ECombatMode::RangeMode)
	{
		TargetSocket += FString(TEXT("_Range"));
		if (SocketName == EEquipmentSocketName::WeaponSocketL)
		{
			Type = EEquipmentType::Bow;
		}
	}
	else if (CurrentCombatMode == ECombatMode::DualBladeMode)
	{
		TargetSocket += FString(TEXT("_DualBlade"));
		if (SocketName == EEquipmentSocketName::WeaponSocketR)
		{
			Type = EEquipmentType::DualBladeL;
		}
		else if (SocketName == EEquipmentSocketName::WeaponSocketL)
		{
			Type = EEquipmentType::DualBladeR;
		}
	}

	if (Type == EEquipmentType::None)
	{
		return;

	}

	USkeletalMeshComponent* SkelComp = GetMesh();
	for (USceneComponent* ChildComp : SkelComp->GetAttachChildren())
	{
		if (ChildComp->GetAttachSocketName() == m_EquipmentBackSocketNames[Type])
		{
			// Detach
			ChildComp->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);

			// Attach to new socket
			ChildComp->AttachToComponent(SkelComp, FAttachmentTransformRules::SnapToTargetIncludingScale, *TargetSocket);

			break;
		}
	}
	
	/*
	ECombatMode CurrentCombatMode = ECombatMode(CastChecked<IPlayerControllerInterface>(GetController())->GetCombatMode());

	TSoftObjectPtr<USkeletalMesh> MeshAsset;
	FString TargetSocket =  m_EquipmentSocketNames[SocketName].ToString();

	// (임시) 하드코딩으로 되어 있어서 수정이 필요하다 . 
	if (CurrentCombatMode == ECombatMode::IdleMode)
	{
		MeshAsset = m_IdleWeaponMeshes[SocketName];
		TargetSocket += FString(TEXT("_Idle"));
	}
	else if (CurrentCombatMode == ECombatMode::MeleeMode)
	{
		MeshAsset = m_MeleeWeaponMeshes[SocketName];
		TargetSocket += FString(TEXT("_Melee"));
	}
	else if (CurrentCombatMode == ECombatMode::RangeMode)
	{
		MeshAsset = m_RangeWeaponMeshes[SocketName];
		TargetSocket += FString(TEXT("_Range"));
	}

	if (MeshAsset.IsNull() == false)
	{
		USkeletalMeshComponent* SkelComp = GetMesh();
		FTransform SocketRelativeTransform = SkelComp->GetSocketTransform(*TargetSocket, RTS_ParentBoneSpace);


		USkeletalMesh* LoadedMesh = MeshAsset.LoadSynchronous();
		m_EquipmentMeshComponents[SocketName]->SetSkeletalMesh(LoadedMesh);
		m_EquipmentMeshComponents[SocketName]->SetRelativeTransform(SocketRelativeTransform);
		m_EquipmentMeshComponents[SocketName]->AttachToComponent(SkelComp, FAttachmentTransformRules::KeepRelativeTransform, m_EquipmentSocketNames[SocketName]);
		m_EquipmentMeshComponents[SocketName]->SetHiddenInGame(false);
		m_IsEquippedList.SetEquipped(SocketName, true);
	}
	*/

}

void AGASPlayerCharacter::UnEquip(EEquipmentSocketName SocketName, EEquipmentType Type)
{

	USkeletalMeshComponent* SkelComp = GetMesh();

	ECombatMode CurrentCombatMode = ECombatMode(CastChecked<IPlayerControllerInterface>(GetController())->GetCombatMode());
	FString SourceSocket = m_EquipmentSocketNames[SocketName].ToString();

	// (임시) 하드코딩으로 되어 있어서 수정이 필요하다 . 
	if (CurrentCombatMode == ECombatMode::IdleMode)
	{
		SourceSocket += FString(TEXT("_Idle"));
		// (임시) 비무장은 장비 기능이 아직 없어서 패스하도록 한다. 
		return;
	}
	else if (CurrentCombatMode == ECombatMode::MeleeMode)
	{
		SourceSocket += FString(TEXT("_Melee"));
	}
	else if (CurrentCombatMode == ECombatMode::RangeMode)
	{
		SourceSocket += FString(TEXT("_Range"));
	}
	else if (CurrentCombatMode == ECombatMode::DualBladeMode)
	{
		SourceSocket += FString(TEXT("_DualBlade"));
	}


	for (USceneComponent* ChildComp : SkelComp->GetAttachChildren())
	{
		if (ChildComp->GetAttachSocketName() == SourceSocket)
		{
			Type = EEquipmentType(CastChecked<AGASWeaponBase>(ChildComp->GetOwner())->GetEquipmentType());
			if(Type == EEquipmentType::None)
			{
				return;
			}


			FName TargetSocket = m_EquipmentBackSocketNames[Type];
			// Detach
			ChildComp->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);

			// Attach to new socket
			ChildComp->AttachToComponent(SkelComp, FAttachmentTransformRules::SnapToTargetIncludingScale, TargetSocket);


			break;
		}
	}



	//m_EquipmentMeshComponents[SocketName]->SetSkeletalMesh(nullptr);
	//m_EquipmentMeshComponents[SocketName]->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	//m_EquipmentMeshComponents[SocketName]->SetHiddenInGame(true);
	//m_IsEquippedList.SetEquipped(SocketName, false);
}

#pragma endregion


#pragma region GameplayTag Function
const FGameplayTag AGASPlayerCharacter::GetCombatModeTag() const
{
	if (m_AbilitySystemComponent != nullptr)
	{
		FGameplayTagContainer ActiveTags;
		TArray<FGameplayTag> MatchedTags;
		m_AbilitySystemComponent->GetOwnedGameplayTags(ActiveTags);

		for (const FGameplayTag& Tag : ActiveTags)
		{
			if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Player.CombatMode"))) == true) // 부모 태그와 계층적으로 일치하는지 검사
			{
				return Tag;
			}
		}
	}
	return FGameplayTag::EmptyTag;
}
UPawnCombatComponent* AGASPlayerCharacter::GetPawnCombatComponent() const
{
	return m_PlayerCombatComponent;
}
#pragma endregion

void AGASPlayerCharacter::SetRangeGaugeBar(bool bVisible)
{
	 m_RangeGaugeBar->SetVisibility(bVisible); 
}


