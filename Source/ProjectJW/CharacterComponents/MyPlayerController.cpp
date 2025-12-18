// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterComponents/MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "Character/CharacterBase.h"
#include "Character/PlayerCharacter.h"
#include "Character/CharacterControlData.h"


AMyPlayerController::AMyPlayerController()
	:m_IsRotateToMouse(false)
{
	m_CurrentCharacterControlType = ECharacterControlType::Quater;
	m_ClickActions.Add(FName("ChangeControl"), nullptr);

	m_ControlMode = EPlayerControlMode::NormalMode;
	m_CachedInputVector = FVector2D::ZeroVector;
}

void AMyPlayerController::BeginPlay()
{
	
	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode);

	//Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(m_DefaultMappingContext, 0);
	}


	SetCharacterControl(m_CurrentCharacterControlType);
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent)) 
	{

		EnhancedInputComponent->BindAction(m_ClickActions[FName("ChangeControl")], ETriggerEvent::Triggered, this, &AMyPlayerController::ChangeCharacterControl);
		EnhancedInputComponent->BindAction(m_ShoulderMoveAction, ETriggerEvent::Triggered, this, &AMyPlayerController::ShoulderMove);
		EnhancedInputComponent->BindAction(m_ShoulderLookAction, ETriggerEvent::Triggered, this, &AMyPlayerController::ShoulderLook);
		EnhancedInputComponent->BindAction(m_ShoulderMoveAction, ETriggerEvent::Completed, this, &AMyPlayerController::ReleaseMove);
		EnhancedInputComponent->BindAction(m_QuaterMoveAction, ETriggerEvent::Triggered, this, &AMyPlayerController::QuaterMove);
		EnhancedInputComponent->BindAction(m_QuaterMoveAction, ETriggerEvent::Completed, this, &AMyPlayerController::ReleaseMove);


	}

}

void AMyPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (m_IsRotateToMouse == true)
	{
		RotateCharacterToMouse();
	}
}

void AMyPlayerController::UpdateCharacterControl() 
{
	SetCharacterControl(m_CurrentCharacterControlType);
}

void AMyPlayerController::ChangeCharacterControl()
{
	m_CurrentCharacterControlType = ECharacterControlType((uint8(m_CurrentCharacterControlType) + uint8(ECombatMode::End)) % uint8(ECharacterControlType::End));

	// 인자로 값 변경.
	SetCharacterControl(m_CurrentCharacterControlType);
}

void AMyPlayerController::SetCharacterControl(ECharacterControlType NewCharacterControlType)
{
	UCharacterControlData* NewCharacterControl = m_CharacterControlManager[NewCharacterControlType];
	check(NewCharacterControl);

	CastChecked<ACharacterBase>(GetPawn())->SetCharacterControlData(NewCharacterControl);

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		UInputMappingContext* NewMappingContext = NewCharacterControl->InputMappingContext;
		if (NewMappingContext)
		{
			Subsystem->AddMappingContext(NewMappingContext, 0);
		}
	}

	m_CurrentCharacterControlType = NewCharacterControlType;
}

void AMyPlayerController::ShoulderMove(const FInputActionValue& Value)
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		SetCachedInputVector(Value.Get<FVector2D>());
		CastChecked<APlayerCharacter>(GetPawn())->ShoulderMove(Value.Get<FVector2D>());
	}
}

void AMyPlayerController::ShoulderLook(const FInputActionValue& Value)
{
	CastChecked<APlayerCharacter>(GetPawn())->ShoulderLook(Value.Get<FVector2D>());
}

void AMyPlayerController::QuaterMove(const FInputActionValue& Value)
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		SetCachedInputVector(Value.Get<FVector2D>());
		CastChecked<APlayerCharacter>(GetPawn())->QuaterMove(Value.Get<FVector2D>());
	}
}

void AMyPlayerController::ReleaseMove(const FInputActionValue& Value)
{
	if (m_ControlMode == EPlayerControlMode::NormalMode ||
		m_ControlMode == EPlayerControlMode::NoSystemInput)
	{
		CastChecked<APlayerCharacter>(GetPawn())->ReleaseMove(Value.Get<FVector2D>());
	}
}

void AMyPlayerController::SetCombatMode(uint8 Mode)
{
	m_CombatMode = ECombatMode(Mode); 

	// Update CurrentCharacterControlType			// 계속 두개의 열거형을 맞춰줘야해서 코드가 비대해지는 문제가 있다...
	uint8 Index = uint8(m_CurrentCharacterControlType) / uint8(ECombatMode::End);
	m_CurrentCharacterControlType = ECharacterControlType(Index * uint8(ECombatMode::End) + uint8(m_CombatMode));
	SetCharacterControl(m_CurrentCharacterControlType);
}

const FVector2D& AMyPlayerController::GetCachedInputVector()
{
	return m_CachedInputVector;
}

void AMyPlayerController::SetCachedInputVector(FVector2D Value)
{
	m_CachedInputVector = Value;
}

void AMyPlayerController::RotateCharacterToMouse()
{
	FHitResult HitResult;
	if (GetHitResultUnderCursor(ECC_Visibility, true, HitResult) == true)
	{
		ACharacterBase* MyCharacter = Cast<ACharacterBase>(GetPawn());
		if (MyCharacter != nullptr)
		{
			FVector CharLoc = MyCharacter->GetActorLocation();
			FVector TargetDir = HitResult.ImpactPoint - CharLoc;
			TargetDir.Z = 0.f; // Z축 고정

			FRotator LookAtRot = TargetDir.Rotation();
			LookAtRot.Pitch = 0.f;
			LookAtRot.Roll = 0.f;

			MyCharacter->RotateToInterp(FVector2D(TargetDir.X, TargetDir.Y));
			//MyCharacter->SetActorRotation(LookAtRot);
		}
	}

}

// 마우스 클릭 참고용 

/*
void AMyTest_TopDownPlayerController::OnInputStarted()
{
	if (m_bGamePlayControllable == false)return;
	StopMovement();
}

// Triggered every frame when the input is held down
void AMyTest_TopDownPlayerController::OnSetDestinationTriggered()
{
	if (m_bGamePlayControllable == false)return;

	// We flag that the input is being pressed
	m_FollowTime += GetWorld()->GetDeltaSeconds();

	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (m_bIsTouch)
	{
		bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, ECollisionChannel::ECC_Visibility, true, Hit);
	}
	else
	{
		// 커서일 경우
		bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful == true)
	{
		m_CachedDestination = Hit.Location;
	}

	// Move towards mouse pointer or touch
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn != nullptr)
	{
		FVector WorldDirection = (m_CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
		ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
	}
}

void AMyTest_TopDownPlayerController::OnSetDestinationReleased()
{
	if (m_bGamePlayControllable == false)return;
	// If it was a short press
	if (m_FollowTime <= ShortPressThreshold)
	{
		// We move there and spawn some particles
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, m_CachedDestination);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, m_CachedDestination, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);

		// 상호작용 확인선
		if (PerformLineTrace() == true)
		{
			// 상호작용하는 액터를 눌러도 이동도 가능 

		}
	}

	m_FollowTime = 0.f;
}
*/