// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GASCursorWidget.h"
#include "GASCursorWidget.h"
#include "Interface\PlayerControllerInterface.h"
#include "Components/WidgetSwitcher.h"


UGASCursorWidget::UGASCursorWidget()
{
}

void UGASCursorWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// (문제) 컨트롤러가 Nullptr
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IPlayerControllerInterface* PCI = Cast<IPlayerControllerInterface>(PC))
	{
		SetOwningPlayer(GetWorld()->GetFirstPlayerController());
		PCI->OnChangeCombatMode().AddUObject(this, &UGASCursorWidget::UpdateCombatMode);
	}
}

void UGASCursorWidget::UpdateCombatMode()
{
	if (IPlayerControllerInterface* PCI = Cast<IPlayerControllerInterface>(GetOwningPlayer()))
	{
		if (WidgetSwitcher != nullptr)
		{
			WidgetSwitcher->SetActiveWidgetIndex(PCI->GetCombatMode());
		}
	}
}
