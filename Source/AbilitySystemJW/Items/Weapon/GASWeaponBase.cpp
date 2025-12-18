// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapon/GASWeaponBase.h"
#include "Components/BoxComponent.h"

// Sets default values
AGASWeaponBase::AGASWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	m_WeaponMesh_SM = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh_SM"));
	SetRootComponent(m_WeaponMesh_SM);

	m_WeaponMesh_SK = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh_SK"));
	m_WeaponMesh_SK->SetupAttachment(GetRootComponent());
	

	m_WeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
	m_WeaponCollisionBox->SetupAttachment(GetRootComponent());
	m_WeaponCollisionBox->SetBoxExtent(FVector(20.f));
	m_WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	m_WeaponCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &AGASWeaponBase::OnCollisionBoxBeginOverlap);
	m_WeaponCollisionBox->OnComponentEndOverlap.AddUniqueDynamic(this, &AGASWeaponBase::OnCollisionBoxEndOverlap);

}

void AGASWeaponBase::OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();

	checkf(WeaponOwningPawn, TEXT("Forgot to assign an instiagtor as the owning pawn for the weapon: %s"), *GetName());

	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (WeaponOwningPawn != HitPawn)
		{
			OnWeaponHitTarget.ExecuteIfBound(OtherActor);
		}

		//TODO:Implement hit check for enemy characters
	}
}

void AGASWeaponBase::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();

	checkf(WeaponOwningPawn, TEXT("Forgot to assign an instiagtor as the owning pawn for the weapon: %s"), *GetName());

	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (WeaponOwningPawn != HitPawn)
		{
			OnWeaponPulledFromTarget.ExecuteIfBound(OtherActor);
		}

		//TODO:Implement hit check for enemy characters
	}
}



