// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Header/GlobalEnum.h"
#include "GASWeaponBase.generated.h"

class UBoxComponent;
DECLARE_DELEGATE_OneParam(FOnTargetInteractedDelegate, AActor*)


UCLASS()
class ABILITYSYSTEMJW_API AGASWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGASWeaponBase();

	UFUNCTION()
	virtual void OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	virtual void OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);


public:
	FORCEINLINE UBoxComponent* GetWeaponCollisionBox() const { return m_WeaponCollisionBox; }
	FORCEINLINE EEquipmentType GetEquipmentType() const { return m_EquipmentType; }

public:
	FOnTargetInteractedDelegate OnWeaponHitTarget;
	FOnTargetInteractedDelegate OnWeaponPulledFromTarget;

protected:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Weapons")
	TObjectPtr<UStaticMeshComponent> m_WeaponMesh_SM;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	TObjectPtr<USkeletalMeshComponent> m_WeaponMesh_SK;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	TObjectPtr<UBoxComponent> m_WeaponCollisionBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	EEquipmentType m_EquipmentType;
};
