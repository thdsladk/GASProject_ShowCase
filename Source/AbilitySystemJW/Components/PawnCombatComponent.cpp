// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PawnCombatComponent.h"
#include "Items/Weapon/GASWeaponBase.h"

#include "Components/BoxComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

#include "Header/JWHeader.h"


void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AGASWeaponBase* InWeaponToRegister, bool bRegisterAsEquippedWeapon)
{
	checkf(m_CharacterCarriedWeaponMap.Contains(InWeaponTagToRegister) == false, TEXT("A named named %s has already been added as carried weapon"), *InWeaponTagToRegister.ToString());
	check(InWeaponToRegister);

	m_CharacterCarriedWeaponMap.Emplace(InWeaponTagToRegister, InWeaponToRegister);

	//InWeaponToRegister->OnWeaponHitTarget.BindUObject(this, &UPawnCombatComponent::OnHitTargetActor);
	//InWeaponToRegister->OnWeaponPulledFromTarget.BindUObject(this, &UPawnCombatComponent::OnWeaponPulledFromTargetActor);

	if (bRegisterAsEquippedWeapon)
	{
		AddCurrentEquippedWeapon(InWeaponToRegister->GetEquipmentType(), InWeaponTagToRegister);
	}

	//const FString WeaponString = FString::Printf(TEXT("A weapon named: %s has been registered using the tag %s"), *InWeaponToRegister->GetName(), *InWeaponTagToRegister.ToString());
	//Debug::Print(WeaponString);
}

AGASWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
	if (m_CharacterCarriedWeaponMap.Contains(InWeaponTagToGet) == true)
	{
		if (AGASWeaponBase* const* FoundWeapon = m_CharacterCarriedWeaponMap.Find(InWeaponTagToGet))
		{
			return *FoundWeapon;
		}
	}
	return nullptr;
}

AGASWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon(EEquipmentType Type) const
{
	if (m_CurrentEquippedWeaponTags[Type].IsValid() == false)
	{
		return nullptr;
	}

	return GetCharacterCarriedWeaponByTag(m_CurrentEquippedWeaponTags[Type]);
}

TArray<AGASWeaponBase*> UPawnCombatComponent::GetCharacterAllCurrentEquippedWeapons() const
{
	if (m_CurrentEquippedWeaponTags.IsEmpty() == true)
	{
		return TArray<AGASWeaponBase*>();
	}
	TArray<AGASWeaponBase*> WeaponList;
	
	for (auto& Pair : m_CurrentEquippedWeaponTags)
	{
		WeaponList.Add(GetCharacterCarriedWeaponByTag(Pair.Value));
	}
	return WeaponList;
}

void UPawnCombatComponent::AddCurrentEquippedWeapon(EEquipmentType Type, FGameplayTag InWeaponTagToRegister)
{
	m_CurrentEquippedWeaponTags.Add(Type, InWeaponTagToRegister);

	ApplyEquipmentEffect(Type, GetCharacterCarriedWeaponByTag(InWeaponTagToRegister));
}

void UPawnCombatComponent::RemoveCurrentEquippedWeapon(EEquipmentType Type)
{
	RemoveEquipmentEffect(Type);
	m_CurrentEquippedWeaponTags.Remove(Type);
}

void UPawnCombatComponent::ApplyEquipmentEffect(EEquipmentType Type, AGASWeaponBase* Weapon)
{
	// 같은 슬롯에 이미 적용된 효과가 있으면 교체 (중복 적용 방지)
	RemoveEquipmentEffect(Type);

	if (Weapon == nullptr || Weapon->GetEquipmentEffectClass() == nullptr)
	{
		return;
	}

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());
	if (ASC == nullptr)
	{
		return;
	}

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	ContextHandle.AddSourceObject(Weapon);

	const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(Weapon->GetEquipmentEffectClass(), Weapon->GetEquipmentEffectLevel(), ContextHandle);
	if (SpecHandle.IsValid() == false)
	{
		return;
	}

	const FActiveGameplayEffectHandle ActiveHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	if (ActiveHandle.IsValid() == true)
	{
		m_EquipmentEffectHandles.Add(Type, ActiveHandle);
	}
}

void UPawnCombatComponent::RemoveEquipmentEffect(EEquipmentType Type)
{
	FActiveGameplayEffectHandle* FoundHandle = m_EquipmentEffectHandles.Find(Type);
	if (FoundHandle == nullptr)
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()))
	{
		ASC->RemoveActiveGameplayEffect(*FoundHandle);
	}
	m_EquipmentEffectHandles.Remove(Type);
}



void UPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	if (ToggleDamageType == EToggleDamageType::CurrentEquippedWeapon)
	{
		ToggleCurrentEquippedWeaponCollision(bShouldEnable);
	}
	else
	{
		ToggleBodyCollsionBoxCollision(bShouldEnable, ToggleDamageType);
	}
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	Debug::Print(TEXT("Target On"), FColor::Blue);
}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
}

void UPawnCombatComponent::ToggleCurrentEquippedWeaponCollision(bool bShouldEnable)
{
	TArray<AGASWeaponBase*> WeaponToToggles = GetCharacterAllCurrentEquippedWeapons();
	for (auto WeaponToToggle : WeaponToToggles)
	{
		check(WeaponToToggle);

		if (bShouldEnable)
		{
			WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}
		else
		{
			WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			m_OverlappedActors.Empty();
		}
	}
}

void UPawnCombatComponent::ToggleBodyCollsionBoxCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
}
