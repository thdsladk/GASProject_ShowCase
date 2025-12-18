// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterComponents/MyPlayerController.h"
#include "GenericTeamAgentInterface.h"
#include "GASPlayerController.generated.h"

class UGASHUD;
/**
 * 
 */
UCLASS()
class ABILITYSYSTEMJW_API AGASPlayerController : public AMyPlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
public:
	AGASPlayerController();

protected:
	virtual void BeginPlay()override;
	virtual void SetupInputComponent()override;

protected:
	void GASInputPressed(int32 InputID);
	void GASInputReleased(int32 InputID);
	void GASInputQuateMove(const FInputActionValue& Value, int32 InputID);

public:
	virtual void UpdateCharacterControl() override;
public:
	void SetInputModeGameOnly();
	void SetInputModeUIOnly();

#pragma region IGenericTeamAgent Interface
public:
	virtual FGenericTeamId GetGenericTeamId()const override;
#pragma endregion

protected:
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = HUD)
	TSubclassOf<UGASHUD> m_HUDClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = HUD)
	TObjectPtr<UGASHUD> m_HUD;

	FGenericTeamId m_PlayerTeamId;

};
