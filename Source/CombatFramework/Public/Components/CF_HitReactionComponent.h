// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Utils/CF_UtilsBlueprintLibrary.h"
#include "CF_HitReactionComponent.generated.h"


class ACF_BaseCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMBATFRAMEWORK_API UCF_HitReactionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCF_HitReactionComponent();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UAnimMontage> HitReactionMontage;
	
	void PlayHitReaction(ESide Side);
	
protected:
	virtual void BeginPlay() override;
	
private:
	TObjectPtr<ACF_BaseCharacter> OwnerCharacter;
	void GetOwnerCharacter();
}; 
