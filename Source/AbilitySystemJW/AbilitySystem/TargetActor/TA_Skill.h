// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TargetActor/TA_Base.h"
#include "TA_Skill.generated.h"


UCLASS()
class ABILITYSYSTEMJW_API ATA_Skill : public ATA_Base
{
	GENERATED_BODY()
public:
	ATA_Skill() {}
protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const override;
};

UCLASS()
class ABILITYSYSTEMJW_API ATA_JWTrace : public ATA_Base
{
	GENERATED_BODY()
public:
	ATA_JWTrace() {}
protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const override;
};

UCLASS()
class ABILITYSYSTEMJW_API ATA_JWMultiTrace : public ATA_Base
{
	GENERATED_BODY()
public:
	ATA_JWMultiTrace() {}
protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const override;
};

UCLASS()
class ABILITYSYSTEMJW_API ATA_JWRadius : public ATA_Base
{
	GENERATED_BODY()
public:
	ATA_JWRadius() {}

protected:
	virtual FGameplayAbilityTargetDataHandle MakeTargetData() const override;
};

