// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CF_UtilsBlueprintLibrary.generated.h"


UENUM(Blueprintable)
enum class ESide : uint8
{
	Left UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right"),
	Forward UMETA(DisplayName = "Forward"),
	Backward UMETA(DisplayName = "Backward")
};

UCLASS()
class COMBATFRAMEWORK_API UCF_UtilsBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Utils|CombatFramework")
	static ESide GetSideFromVector(const FVector& From, const FVector& To);
	
	UFUNCTION(BlueprintCallable, Category = "Utils|CombatFramework")
	static FName GetSideName(ESide Side);
};
