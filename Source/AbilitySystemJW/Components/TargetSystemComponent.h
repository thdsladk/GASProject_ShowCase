// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TargetSystemComponent.generated.h"

class AActor;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ABILITYSYSTEMJW_API UTargetSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTargetSystemComponent();
	void EnableTargetSystem();
public:	
	UFUNCTION(BlueprintCallable)
	AActor* GetTargetActor() const { return m_TargetActor.Get(); }
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void UpdateTargetSystem();
	bool TargetOn();


protected:
	UPROPERTY(EditAnywhere, Category = "Property")
	float m_SearchRadius;

	TWeakObjectPtr<AActor> m_TargetActor;
	FTimerHandle m_UpdateTimerHandle;
};
