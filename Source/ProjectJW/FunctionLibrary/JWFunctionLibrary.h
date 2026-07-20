// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "JWFunctionLibrary.generated.h"

using JWFL = UJWFunctionLibrary;

// Î™®ÏÖò ÏõåÌïë ÌÉÄÍπÉ Í≥µÏö© ÏÉÅÏàò (GA cppÎì§Ïùò ÌååÏùºÎ≥Ñ Ïû¨Ï†ïÏùòÎäî Ïú†ÎãàÌã∞ ÎπåÎìúÏóêÏÑú C2374 Ïû¨Ï†ïÏùò Ï∂©Îèå Ïú†Î∞ú)
inline const FName TargetActorName(TEXT("TargetActor"));

/**
 * 
 */
UCLASS()
class PROJECTJW_API UJWFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	static bool IsDebugMode(AActor* SourceActor);

#pragma region Collision Function
public:
	static bool CheckCollisionTrace_LineSingleByChannel(AActor* SourceActor, float Range, ECollisionChannel TraceChannel, FHitResult& OutHitResult, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_SweepSingleByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, ECollisionChannel TraceChannel, FHitResult& OutHitResult, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_SweepMultiByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FHitResult>& OutHitResults, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_OverlapMultiByChannel(AActor* SourceActor, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FOverlapResult>& OutOverlapResults, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_NearestOverlapByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FOverlapResult>& OutNearestFirstOverlapResults, FName TraceTag = FName(), bool bIgnoreSelf = true);
	
	static bool CheckCollisionTrace_LineSingleByChannel(AActor* SourceActor, const FVector Start,const FVector End, ECollisionChannel TraceChannel, FHitResult& OutHitResult, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_SweepSingleByChannel(AActor* SourceActor, const FVector Start, const FVector End, FCollisionShape Collision, ECollisionChannel TraceChannel, FHitResult& OutHitResult, FName TraceTag = FName(),bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_SweepMultiByChannel(AActor* SourceActor, const FVector Start, const FVector End, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FHitResult>& OutHitResults, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_OverlapMultiByChannel(AActor* SourceActor, const FVector Start, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FOverlapResult>& OutOverlapResults, FName TraceTag = FName(), bool bIgnoreSelf = true);
	static bool CheckCollisionTrace_NearestOverlapByChannel(AActor* SourceActor, const FVector Start, FCollisionShape Collision, ECollisionChannel TraceChannel, TArray<FOverlapResult>& OutNearestFirstOverlapResults, FName TraceTag = FName(), bool bIgnoreSelf = true);

	
	static void Debug_ShapeSingleByChannel(AActor* SourceActor, FVector Position, FCollisionShape Collision, bool HitDetected);
	static void Debug_ShapeSingleByChannel(AActor* SourceActor, float Range, FCollisionShape Collision, bool HitDetected);
	static void Debug_ShapeSingleByChannel(AActor* SourceActor, const FVector Start, const FVector End, FCollisionShape Collision, bool HitDetected);

	static void Debug_Direction(AActor* SourceActor, const FVector Direction, float Length, FColor Color = FColor::Green, float Duration = 1.0f);
	
	// Visibility∑Œ ±‚∫ª º≥¡§¿ª «œ¥¬ ¿Ã¿Ø¥¬ ∫∏¿Ã¥¬ ∆«¡§¿ª Default∑Œ «œ±‚ ¿ß«‘
	static FVector ComputePositionFromMouse(APlayerController* PlayerController, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);
	static void ComputeRotationFromMouse(APlayerController* PlayerController, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);
	static FRotator ComputeLookAtRotationFromMouse(APlayerController* PlayerController, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);

	static FVector ComputePositionFromMouse(AActor* SourceActor, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);
	static void ComputeRotationFromMouse(AActor* SourceActor, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);
	static FRotator ComputeLookAtRotationFromMouse(AActor* SourceActor, ECollisionChannel Channel = ECollisionChannel::ECC_Visibility);

#pragma endregion


#pragma region GameplayTag Function
public:
	static TArray<FString> SplitTagToArray(const FGameplayTag& GameplayTag);
	static TArray<FString> GetTagPrefixArray(const FGameplayTag& GameplayTag, uint32 Index);
	static FString GetTagSegmentAt(const FGameplayTag& GameplayTag, uint32 Index);
	static FString GetTagSuffixString(const FGameplayTag& GameplayTag, uint32 Index);

#pragma endregion


#pragma region MotionWarping Functions
public:
	// ¶°¶° 1∞Ë√˛: «¡∏ÆπÃ∆º∫Í ¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°¶°
	static class UMotionWarpingComponent* GetMotionWarpingComponent(AActor* InActor);

	// æ◊≈Õ »∏¿¸ + ƒ¡∆Æ∑—∑Ø »∏¿¸¿ª «‘≤≤ º≥¡§ (3∞˜ø°º≠ π›∫πµ«¥¯ Ω÷)
	UFUNCTION(BlueprintCallable, Category = "GAS|Warp")
	static void FaceRotation(APawn* InPawn, FRotator InRotation);

	// ∆Ú∏È(XY) πÊ«‚ ∫§≈Õ
	static FVector GetPlanarDirection(const FVector& From, const FVector& To);

	// ∑Á∆Æ∏º«¿Ã∏È øˆ«¡ ≈∏∞Ÿ µÓ∑œ, æ∆¥œ∏È »∏¿¸(+º±≈√¿˚ Launch)¿∏∑Œ ¥Î√º«œ¥¬ ∞¯≈Î Ω∫ƒÃ∑π≈Ê.
	// π›»Ø∞™: ∑Á∆Æ∏º« ∞Ê∑Œ∏¶ ≈¿¿∏∏È true
	static bool WarpOrMove(
		AActor* InActor,
		UAnimMontage* Montage,
		FName WarpTargetName,
		const FVector& TargetLocation,
		const FRotator& TargetRotation,
		const FVector& LaunchVelocity = FVector::ZeroVector);

	static void WarpKnockback(AActor* Self, const AActor* Instigator, FName WarpTargetName,
		UAnimMontage* Montage, float Force);

	static void RemoveWarpTarget(AActor* InActor, FName WarpTargetName);

#pragma endregion

};
