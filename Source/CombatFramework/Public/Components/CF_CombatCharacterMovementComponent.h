// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CF_CombatCharacterMovementComponent.generated.h"

class UCF_CombatComponent;
class ACF_CombatPlayerCharacter;
struct FInputActionValue;

UENUM()
enum class EMovementState
{
	Walking,
	Sprinting,
	Fighting
};

USTRUCT(BlueprintType, Blueprintable)
struct FMovementSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float WalkSpeed = 450.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float SprintSpeed = 600.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float FightSpeed = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta=(ClampMin="0.0"))
	float FightForwardPushDistance = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta=(ClampMin="0.0"))
	float FightForwardPushDuration = 0.18f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	float AttackRotationRate = 2000.0f;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMBATFRAMEWORK_API UCF_CombatCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UCF_CombatCharacterMovementComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	FMovementSettings MovementSettings;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Movement")
	EMovementState CurrentMovementState = EMovementState::Walking;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Movement")
	bool IsInFight();
	
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	void StartSprint();
	void StopSprint();
	
	void SetMovementState(EMovementState NewMovementState);
	void RequestCombatFacingDirection(const FVector& Direction);
	void RequestCharacterCombatForwardPush(const FVector& Direction);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	virtual void PhysicsRotation(float DeltaTime) override;
	
private:
	UPROPERTY()
	TObjectPtr<ACF_CombatPlayerCharacter> CombatPlayerCharacter;
	
	UPROPERTY()
	TObjectPtr<UCF_CombatComponent> CombatComponent;
	
	FRotator CombatTargetRotation = FRotator::ZeroRotator;
	bool bHasCombatFacingTarget = false;
	
	void CacheData();
	
	void CacheCharacter();
	void CacheCombatComponent();
	
};
