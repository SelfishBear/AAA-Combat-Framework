// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CF_BaseCharacter.h"
#include "Interfaces/CF_Damageable.h"
#include "CF_CombatEnemyCharacter.generated.h"

class UCF_HitReactionComponent;

UCLASS()
class COMBATFRAMEWORK_API ACF_CombatEnemyCharacter : public ACF_BaseCharacter, public ICF_Damageable
{
	GENERATED_BODY()

public:
	ACF_CombatEnemyCharacter(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UCF_HitReactionComponent> HitReactionComponent;

	virtual void TakeDamage(float DamageAmount, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	void PerformHitReaction(AActor* DamageCauser);
};
