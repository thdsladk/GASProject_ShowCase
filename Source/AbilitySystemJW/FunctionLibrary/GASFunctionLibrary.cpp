// Fill out your copyright notice in the Description page of Project Settings.


#include "FunctionLibrary/GASFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Interface/PawnCombatInterface.h"
#include "GenericTeamAgentInterface.h"
#include "Kismet/KismetMathLibrary.h"
#include "Tag/JWGameplayTag.h"
#include "AbilitySystemComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

UAbilitySystemComponent* UGASFunctionLibrary::NativeGetASCFromActor(AActor* InActor)
{
    return UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InActor);
}

void UGASFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
    UAbilitySystemComponent* ASC = NativeGetASCFromActor(InActor);

    if (!ASC->HasMatchingGameplayTag(TagToAdd))
    {
        ASC->AddLooseGameplayTag(TagToAdd);
    }
}

void UGASFunctionLibrary::RemoveGameplayTagFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
    UAbilitySystemComponent* ASC = NativeGetASCFromActor(InActor);

    if (ASC->HasMatchingGameplayTag(TagToRemove))
    {
        ASC->RemoveLooseGameplayTag(TagToRemove);
    }
}

bool UGASFunctionLibrary::NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck)
{
    UAbilitySystemComponent* ASC = NativeGetASCFromActor(InActor);
    if (ASC != nullptr)
    {
        return ASC->HasMatchingGameplayTag(TagToCheck);
    }
    else
    {
        return false;
    }
}

void UGASFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, EJWConfirmType& OutConfirmType)
{
    OutConfirmType = NativeDoesActorHaveTag(InActor, TagToCheck) ? EJWConfirmType::Yes : EJWConfirmType::No;
}

UPawnCombatComponent* UGASFunctionLibrary::NativeGetPawnCombatComponentFromActor(AActor* InActor)
{
    check(InActor);

    if (IPawnCombatInterface* PawnCombatInterface = Cast<IPawnCombatInterface>(InActor))
    {
        return PawnCombatInterface->GetPawnCombatComponent();
    }

    return nullptr;
}

UPawnCombatComponent* UGASFunctionLibrary::BP_GetPawnCombatComponentFromActor(AActor* InActor, EJWValidType& OutValidType)
{
    UPawnCombatComponent* CombatComponent = NativeGetPawnCombatComponentFromActor(InActor);

    OutValidType = CombatComponent ? EJWValidType::Valid : EJWValidType::Invalid;

    return CombatComponent;
}

bool UGASFunctionLibrary::IsTargetPawnHostile(APawn* QueryPawn, APawn* TargetPawn)
{
    check(QueryPawn && TargetPawn);

    IGenericTeamAgentInterface* QueryTeamAgent = Cast<IGenericTeamAgentInterface>(QueryPawn->GetController());
    IGenericTeamAgentInterface* TargetTeamAgent = Cast<IGenericTeamAgentInterface>(TargetPawn->GetController());

    if (QueryTeamAgent && TargetTeamAgent)
    {
        return QueryTeamAgent->GetGenericTeamId() != TargetTeamAgent->GetGenericTeamId();
    }

    return false;
}

float UGASFunctionLibrary::GetScalableFloatValueAtLevel(const FScalableFloat& InScalableFloat, float InLevel)
{
    return InScalableFloat.GetValueAtLevel(InLevel);
}

FGameplayTag UGASFunctionLibrary::ComputeHitReactDirectionTag(AActor* InAttacker, AActor* InVictim, float& OutAngleDifference)
{
    check(InAttacker && InVictim);

    const FVector VictimForward = InVictim->GetActorForwardVector();
    const FVector VictimToAttackerNormalized = (InAttacker->GetActorLocation() - InVictim->GetActorLocation()).GetSafeNormal();

    const float DotResult = FVector::DotProduct(VictimForward, VictimToAttackerNormalized);
    OutAngleDifference = UKismetMathLibrary::DegAcos(DotResult);

    const FVector CrossResult = FVector::CrossProduct(VictimForward, VictimToAttackerNormalized);

    // 두 벡터의 외적을 통해서 외적 결과벡터의 Z 값으로 회전 각도를 360도 전부 구한다. 
    if (CrossResult.Z < 0.f)
    {
        OutAngleDifference *= -1.f;
    }

    return FGameplayTag();
}

bool UGASFunctionLibrary::CheckCollisionTrace_SweepSingleByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, ECollisionChannel TraceChannel, FHitResult& OutHitResult, FName TraceTag)
{
    ACharacter* Character = CastChecked<ACharacter>(SourceActor);

    FCollisionQueryParams Params(SCENE_QUERY_STAT(TraceTag), false, Character);
    const FVector Forward = Character->GetActorForwardVector();
    const FVector Start = Character->GetActorLocation() + Forward * Character->GetCapsuleComponent()->GetScaledCapsuleRadius();
    const FVector End = Start + Forward * Range;

    bool HitDetected = Character->GetWorld()->SweepSingleByChannel(OutHitResult, Start, End, FQuat::Identity, TraceChannel, Collision, Params);

    return HitDetected;
}

void UGASFunctionLibrary::Debug_SweepSingleByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, bool HitDetected)
{
    ACharacter* Character = CastChecked<ACharacter>(SourceActor);

    const FVector Forward = Character->GetActorForwardVector();
    const FVector Start = Character->GetActorLocation() + Forward * Character->GetCapsuleComponent()->GetScaledCapsuleRadius();
    const FVector End = Start + Forward * Range;


    switch (Collision.ShapeType)
    {
        case ECollisionShape::Sphere :
        {
            FVector SphereOrigin = Start + (End - Start) * 0.5f;
            float SphereRadius = Collision.GetSphereRadius(); 
            FColor DrawColor = HitDetected ? FColor::Green : FColor::Red;

            DrawDebugSphere(
                Character->GetWorld(),
                SphereOrigin,
                SphereRadius,
                16,                // 세그먼트 수 (디버그용)
                DrawColor,
                false,
                5.0f
            );

            break;
        }
        case ECollisionShape::Box:
        {
            FVector BoxOrigin = Start + (End - Start) * 0.5f;
            FVector BoxExtent = Collision.GetBox(); 
            FColor DrawColor = HitDetected ? FColor::Green : FColor::Red;

            DrawDebugBox(
                Character->GetWorld(),
                BoxOrigin,
                BoxExtent,
                FRotationMatrix::MakeFromZ(Forward).ToQuat(),
                DrawColor,
                false,
                5.0f
            );

            break;
        }
        case ECollisionShape::Capsule:
        {
            FVector CapsuleOrigin = Start + (End - Start) * 0.5f;
            float CapsuleHalfHeight = Range * 0.5f;
            FColor DrawColor = HitDetected ? FColor::Green : FColor::Red;

            DrawDebugCapsule(
                Character->GetWorld(),
                CapsuleOrigin, 
                CapsuleHalfHeight, 
                Collision.GetCapsuleRadius(), 
                FRotationMatrix::MakeFromZ(Forward).ToQuat(), 
                DrawColor, 
                false, 
                5.0f
            );
            break;
        }
        default :
        {
            // 여기로 들어오면 잘못 넣은 경우.
            // 로그를 남기자 
            ensure(false);
            break;
        }
    }



}

