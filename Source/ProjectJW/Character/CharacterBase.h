// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/MoveInterface.h"
#include "Interface/EquipmentInterface.h"
#include "Interface/CollisionTeamInterface.h"
#include "Header/GlobalEnum.h"
#include "CharacterBase.generated.h"


class UCameraComponent;
class UInputComponent;
class UAnimInstanceBase;
class UMotionWarpingComponent;

class UCharacterControlData;
class UDA_CollisionTeam;
class UTargetSystemComponent;
class UWidgetSystemComponent;


UCLASS()
class PROJECTJW_API ACharacterBase : public ACharacter, public IMoveInterface, public IEquipmentInterface, public ICollisionTeamInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

protected:
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

public:
	// Called every frame 틱 호출은 아직 필요 없음.
	//virtual void Tick(float DeltaTime) override;

public:
	virtual void SetCharacterControlData(const UCharacterControlData* CharacterControlData);
	UMotionWarpingComponent& GetMotionWarpingComp() { return *m_MotionWarpingComponent; }
	virtual UTargetSystemComponent* GetTargetSystemComponent() const { return nullptr; }

#pragma region Movement Interface
public:
	virtual void ShoulderMove(const FVector2D& Value)override;
	virtual void ShoulderLook(const FVector2D& Value)override;
	virtual void QuaterMove(FVector2D Value)override;
	
	virtual void ReleaseMove(const FVector2D Value)override {}
	virtual void RotateToInterp(FVector2D Value, float InterpSpeed = 720.f)override;

public:
	virtual void StartSprint()override;
	virtual void StopSprint()override;
	virtual void SetSprint(float Ratio)override;

public:
	virtual void InitCameraSpeed()override{}
	virtual void SetCameraSpeed(float NewCameraSpeed)override{}
	virtual void ScaleCameraSpeed(float Scale)override {}
#pragma endregion

#pragma region Equipment Interface
public:
	virtual void Equip(EEquipmentSocketName SocketName, EEquipmentType Type = EEquipmentType::None)override {}
	virtual void UnEquip(EEquipmentSocketName SocketName, EEquipmentType Type = EEquipmentType::None)override {}

#pragma endregion

#pragma region Collision Interface 
public:
	virtual ECollisionChannel GetFriendlyCollisionTeambyChannel()override;
	virtual ECollisionChannel GetNeutralCollisionTeambyChannel()override;
	virtual ECollisionChannel GetHostileCollisionTeambyChannel()override;
#pragma endregion


//  구분선 ( 위는 함수 아래는 멤버 변수 ) 

#pragma region Components Members
protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation, Meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<UAnimInstanceBase> m_AnimInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MotionWarping", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMotionWarpingComponent> m_MotionWarpingComponent;

#pragma endregion

#pragma region Collision Members
protected:
	UPROPERTY(EditAnywhere, Category = "CollisionTeam")
	TObjectPtr<UDA_CollisionTeam> m_CollisionTeamData;
#pragma endregion

// Dead Section
protected:
	virtual void SetDead();
	void PlayDeadMontage();

	float DeadEventDelayTime = 5.0f;


};
