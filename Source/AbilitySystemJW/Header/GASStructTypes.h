// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GASStructTypes.generated.h"

class UGASPlayerLinked_AnimLayer;

USTRUCT(BlueprintType)
struct FPlayerWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGASPlayerLinked_AnimLayer> WeaponAnimLayerToLink;
};



