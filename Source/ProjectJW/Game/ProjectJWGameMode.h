// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ProjectJWGameMode.generated.h"

UCLASS()
class PROJECTJW_API AProjectJWGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AProjectJWGameMode();

	virtual void StartPlay() override;

};



