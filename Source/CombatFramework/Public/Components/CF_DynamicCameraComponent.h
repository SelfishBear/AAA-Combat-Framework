// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CF_DynamicCameraComponent.generated.h"


class UCF_CombatComponent;
class UCF_CombatCharacterMovementComponent;

UENUM(Blueprintable, BlueprintType)
enum class ECameraState : uint8
{
	Free,
	Locked
};

class ACF_CombatPlayerCharacter;
class ACF_CombatEnemyCharacter;
class UCameraComponent;

UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class COMBATFRAMEWORK_API UCF_DynamicCameraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCF_DynamicCameraComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	ECameraState CurrentCameraState = ECameraState::Free;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float CameraLockSpeed = 5.0f;

	void SwitchCameraMode();
	
protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	bool TryFindTargetToLockOn();
	virtual void LockCamera();
	virtual void UnlockCamera();
	
	virtual void PerformCameraLock();
	
private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera|Targeting", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float TargetSearchRadius = 1000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera|Targeting", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ACF_CombatEnemyCharacter> CurrentTarget;

	UPROPERTY()
	TObjectPtr<UCameraComponent> MainCamera;

	UPROPERTY()
	TObjectPtr<ACF_CombatPlayerCharacter> OwnerCharacter;
	
	UPROPERTY()
	TObjectPtr<UCF_CombatCharacterMovementComponent> MovementComponent;
	
	UPROPERTY()
	TObjectPtr<UCF_CombatComponent> CharacterCombatComponent;
	
	void CacheData();
	void CacheOwnerCharacter();
	void CacheCharacterCamera();
	void CacheCharacterMovement();
	void CacheCombatComponent();
};
