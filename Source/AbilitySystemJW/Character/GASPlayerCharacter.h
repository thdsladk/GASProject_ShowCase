// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/PlayerCharacter.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "Header/GlobalEnum.h"
#include "Interface/PawnCombatInterface.h"
#include "Interface/WidgetInterface.h"
#include "GASPlayerCharacter.generated.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UGameplayEffect;
class UInputComponent;
class USkeletalMesh;

class UGASWidgetComponent;
class UDA_StartupCharacter;
class UPlayerCombatComponent;
class UTargetSystemComponent;


/**
 * 
 */
UCLASS(Blueprintable)
class ABILITYSYSTEMJW_API AGASPlayerCharacter : public  APlayerCharacter, public IAbilitySystemInterface, public IPawnCombatInterface, public IWidgetInterface
{
	GENERATED_BODY()
	
public:
	AGASPlayerCharacter();
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay()override;

public:
	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;

#pragma region GetSet Functions
public:
	FORCEINLINE UPlayerCombatComponent* GetPlayerCombatComponent() const { return m_PlayerCombatComponent; }
	virtual UTargetSystemComponent* GetTargetSystemComponent() const override{ return m_TargetSystemComponent; }


#pragma endregion

#pragma region Movement Interface
public:
	virtual void ShoulderMove(const FVector2D& Value)override;
	virtual void ShoulderLook(const FVector2D& Value)override;
	virtual void QuaterMove(FVector2D Value)override;

	virtual void ReleaseMove(const FVector2D Value)override;

#pragma endregion

public:
	void GASInputPressed(int32 InputID);
	void GASInputReleased(int32 InputID);
	void GASInputQuateMove(const FVector2D& Value, int32 InputID);

	UFUNCTION()
	virtual void OnOutOfHealth();

#pragma region Equipment Interface
public:
	virtual void Equip(EEquipmentSocketName SocketName, EEquipmentType Type = EEquipmentType::None)override;
	virtual void UnEquip(EEquipmentSocketName SocketName, EEquipmentType Type = EEquipmentType::None)override;

#pragma endregion

#pragma region GameplayTag Function
public:
	const FGameplayTag GetCombatModeTag() const;
#pragma endregion

#pragma region PawnCombat Interface
public:
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
#pragma endregion

#pragma region Widget Interface
public:
	virtual void SetRangeGaugeBar(bool bVisible) override;
#pragma endregion

	////////////////////			Member				//////////////////////	

#pragma region Component Members
protected:
	/** Ability System */	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Abilities")
	TObjectPtr <UAbilitySystemComponent> m_AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Combat", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPlayerCombatComponent> m_PlayerCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|TargetSystem", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTargetSystemComponent> m_TargetSystemComponent;
#pragma endregion

#pragma region Widget Components
protected:
	UPROPERTY(VisibleAnywhere, Category = "WidgetComp")
	TObjectPtr<UGASWidgetComponent> m_GaugeBar;

	UPROPERTY(VisibleAnywhere, Category = "WidgetComp")
	TObjectPtr<UGASWidgetComponent> m_RangeGaugeBar;

#pragma endregion

#pragma region Weapon MeshData
protected:

	TMap<EEquipmentSocketName, FName> m_EquipmentSocketNames;
	TMap<EEquipmentType, FName> m_EquipmentBackSocketNames;

#pragma endregion

#pragma region Weapon Stats
protected:
	UPROPERTY(EditAnywhere, Category = Weapon)
	float m_WeaponRange;

	UPROPERTY(EditAnywhere, Category = Weapon)
	float m_WeaponAttackRate;

#pragma endregion

#pragma region Ability System Members
protected:
	/** Ability System */
	TArray <TSubclassOf <UGameplayAbility>> m_StartAbilities;
	TMap<EInputAbilityID, TSubclassOf<UGameplayAbility>> m_StartInputAbilities;
	TArray<TSubclassOf<UGameplayAbility>> m_PassiveAbilities;
	TSubclassOf<UGameplayAbility> m_SkillAbilityClass;
	TArray<TSubclassOf<UGameplayEffect>> m_StartupEffects;

	UPROPERTY(EditAnywhere, Category = "GAS|AbilityData")
	TSoftObjectPtr<UDA_StartupCharacter> m_StartupCharacterData;


#pragma endregion

#pragma region DoubleTab Members
protected:
	uint8 m_bDoubleTab : 1;
	float m_DoubleTabLimit;
	FTimerHandle m_DoubleTabTimer;
	FVector2D m_preDirection;
#pragma endregion

};
