// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/DamageFontWidget.h"
#include "Components/TextBlock.h"
#include "AbilitySystemComponent.h"
#include "Attribute/CharacterAttributeSet.h"
#include "TimerManager.h"
#include "Engine/World.h"

UDamageFontWidget::UDamageFontWidget()
	:m_IsPlay(false)
{
}

void UDamageFontWidget::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	if (m_AbilitySystemComponent != nullptr)
	{
		m_AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UCharacterAttributeSet::GetDamageAttribute()).AddUObject(this, &UDamageFontWidget::OnTextBlockChanged);
	}

	SetVisibility(ESlateVisibility::Hidden);

}

void UDamageFontWidget::InitializeDamageFont(float InDamage) 
{
	m_CurrentDamage = InDamage; 
	UpdateTextBlock(); 
}

void UDamageFontWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 애니메이션이 있으면 완료 바인딩
	if (Upper != nullptr)
	{
		FWidgetAnimationDynamicEvent FinishedEvent;
		FinishedEvent.BindDynamic(this, &UDamageFontWidget::OnLifeTimeEnded);
		BindToAnimationFinished(Upper, FinishedEvent);
	}
	else
	{
		OnLifeTimeEnded();
	}
}

void UDamageFontWidget::NativeDestruct()
{
	// 안전장치: 파괴 시에도 델리게이트/타이머 정리
	CleanupAndRemove();

	Super::NativeDestruct();
}

void UDamageFontWidget::OnTextBlockChanged(const FOnAttributeChangeData& ChangeData)
{
	if (m_IsPlay == true) return;


	m_CurrentDamage = ChangeData.NewValue;
	if (m_CurrentDamage > 0.f)
	{
		SetVisibility(ESlateVisibility::Visible);
		if (Upper != nullptr)
		{
			m_IsPlay = true;
			PlayAnimation(Upper);
		}
		UpdateTextBlock();
	}
}

void UDamageFontWidget::UpdateTextBlock()
{
	if (DamageText)
	{
		FString GaugeString = FString::Printf(TEXT(" %.0f "), m_CurrentDamage);
		DamageText->SetText(FText::FromString(GaugeString));
		DamageText->SetColorAndOpacity(m_NormalColor);
		m_CurrentDamage = 0.f;
	}
}

void UDamageFontWidget::OnLifeTimeEnded()
{
	// 타임아웃으로 호출되면 정리
	CleanupAndRemove();
}

void UDamageFontWidget::CleanupAndRemove()
{
	if (m_AbilitySystemComponent != nullptr)
	{
		m_AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UCharacterAttributeSet::GetHealthAttribute()).Remove(m_DamageChangeHandle);
	}

	// 실제 위젯 제거
	RemoveFromParent();
}