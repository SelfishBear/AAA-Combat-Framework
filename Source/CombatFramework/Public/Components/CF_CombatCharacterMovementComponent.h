// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CF_CombatCharacterMovementComponent.generated.h"

class ACF_CombatEnemyCharacter;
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Targeting")
	float RotationInterpSpeed = 3.0f;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool GetIsInCombat() const { return bIsInCombat; }

	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);
	
	void StartSprint();

	void StopSprint();
	
	void SetMovementState(EMovementState NewMovementState);

	void RequestCombatFacingDirection(const FVector& Direction);

	void RequestCharacterCombatForwardPush(const FVector& Direction);
	
	bool GetCanLook() const { return bCanLook; }
	
	void SetCanLook(bool NewCanLook) { bCanLook = NewCanLook; }
	
	bool GetHasTarget() const { return bHasTarget; }
	
	void SetHasTarget(bool NewTarget, AActor* Target);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	virtual void PhysicsRotation(float DeltaTime) override;

	void PerformCombatRotationToTarget();
	void HandleCombatMontageStateChanged(bool IsInCombat);
	void SubscribeCombatStateChanged();

private:
	UPROPERTY()
	TObjectPtr<ACF_CombatPlayerCharacter> CombatPlayerCharacter;

	UPROPERTY()
	TObjectPtr<UCF_CombatComponent> CombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Targeting", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> CurrentTarget;

	FRotator CombatTargetRotation = FRotator::ZeroRotator;
	bool bHasCombatFacingTarget = false;

	bool bCanLook = true;

	bool bHasTarget = false;

	bool bIsInCombat = false;

	void CacheData();
	void CacheCharacter();
	void CacheCombatComponent();
};
