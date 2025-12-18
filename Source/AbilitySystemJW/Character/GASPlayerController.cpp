// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/GASPlayerController.h"
#include "AbilitySystemGlobals.h"
#include "EnhancedInputComponent.h"
#include "UI/GASHUD.h"

#include "Character/GASPlayerCharacter.h"

AGASPlayerController::AGASPlayerController()
{
	m_ClickActions.Add(FName("Jump"), nullptr);
	m_ClickActions.Add(FName("Attack"), nullptr);
	m_ClickActions.Add(FName("Skill"), nullptr);
	m_ClickActions.Add(FName("Sprint"), nullptr);
	m_ClickActions.Add(FName("QuaterMove"), nullptr);

	m_ClickActions.Add(FName("ChangeCombatMode"), nullptr);
	m_ClickActions.Add(FName("RangeAttack"), nullptr);
	m_ClickActions.Add(FName("RangeAttackShot"), nullptr);
	m_ClickActions.Add(FName("Defense"), nullptr);
	m_ClickActions.Add(FName("SkillQ"), nullptr);
	m_ClickActions.Add(FName("SkillE"), nullptr);
	m_ClickActions.Add(FName("SkillR"), nullptr);


	// 마우스 커서 표시
	bShowMouseCursor = true;
	//bEnableClickEvents = true;
	//bEnableMouseOverEvents = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CurrentMouseCursor = EMouseCursor::Default;
	
	m_PlayerTeamId = FGenericTeamId(0);
	
}

void AGASPlayerController::BeginPlay()
{
	Super::BeginPlay();

	m_HUD = CreateWidget<UGASHUD>(this, m_HUDClass);
	if(m_HUD != nullptr)
	{
		m_HUD->AddToViewport();
	}

	SetInputModeGameOnly();

}

void AGASPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsValid(InputComponent))
	{
		UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

		EnhancedInputComponent->BindAction(m_ClickActions[FName("Jump")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 0);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Jump")], ETriggerEvent::Completed, this, &AGASPlayerController::GASInputReleased, 0);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Attack")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 1);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Attack")], ETriggerEvent::Completed, this, &AGASPlayerController::GASInputReleased, 1);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Skill")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 2);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Sprint")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 3);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Sprint")], ETriggerEvent::Completed, this, &AGASPlayerController::GASInputReleased, 3);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("QuaterMove")], ETriggerEvent::Started, this, &AGASPlayerController::GASInputQuateMove, 4);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("ChangeCombatMode")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 5);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("RangeAttack")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 6);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("RangeAttackShot")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputReleased, 6);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Defense")], ETriggerEvent::Started, this, &AGASPlayerController::GASInputPressed, 7);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("Defense")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputReleased, 7);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("SkillQ")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 8);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("SkillE")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 9);
		EnhancedInputComponent->BindAction(m_ClickActions[FName("SkillR")], ETriggerEvent::Triggered, this, &AGASPlayerController::GASInputPressed, 10);



	}
}

void AGASPlayerController::GASInputPressed(int32 InputID) 
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoMovementInput ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		// 예외 처리 부분 특정모드에서 특정 인풋은 안되도록 
		if (m_CombatMode == ECombatMode::RangeMode && InputID == 1)return;
		if (m_CombatMode != ECombatMode::RangeMode && InputID == 6)return;


		CastChecked<AGASPlayerCharacter>(GetPawn())->GASInputPressed(InputID);
	}
}

void AGASPlayerController::GASInputReleased(int32 InputID)
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoMovementInput ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		// 예외 처리 부분 특정모드에서 특정 인풋은 안되도록 
		if (m_CombatMode == ECombatMode::RangeMode && InputID == 1)return;
		if (m_CombatMode != ECombatMode::RangeMode && InputID == 6)return;


		CastChecked<AGASPlayerCharacter>(GetPawn())->GASInputReleased(InputID);
	}
}

void AGASPlayerController::GASInputQuateMove(const FInputActionValue& Value, int32 InputID)
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoMovementInput ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		SetCachedInputVector(Value.Get<FVector2D>());

		CastChecked<AGASPlayerCharacter>(GetPawn())->GASInputQuateMove(Value.Get<FVector2D>(), InputID);
	}
}

void AGASPlayerController::UpdateCharacterControl()
{
	Super::UpdateCharacterControl();

}

void AGASPlayerController::SetInputModeGameOnly()
{
	FInputModeGameOnly InputMode;
	InputMode.SetConsumeCaptureMouseDown(false);
	SetInputMode(InputMode);
}
	
void AGASPlayerController::SetInputModeUIOnly()
{
	// 아직 미완성 
	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
}

FGenericTeamId AGASPlayerController::GetGenericTeamId() const
{
	return m_PlayerTeamId;
}
