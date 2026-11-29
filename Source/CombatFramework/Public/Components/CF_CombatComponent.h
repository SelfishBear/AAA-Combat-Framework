// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CF_CombatComponent.generated.h"

UENUM(BlueprintType)
enum class EAttackType : uint8
{
	GroundAttack UMETA(DisplayName = "Ground Attack"),
	AirAttack UMETA(DisplayName = "Air Attack")
};

USTRUCT(Blueprintable, BlueprintType)
struct FAttackInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	EAttackType AttackType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float DamageAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	FName StartSocketName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	FName EndSocketName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float AttackRadius;
};

class UCF_CombatDataAsset;
class UAnimMontage;
class ACF_CombatPlayerCharacter;
class APawn;

DECLARE_MULTICAST_DELEGATE_OneParam(FCombatMontageStateChanged, bool);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMBATFRAMEWORK_API UCF_CombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCF_CombatComponent();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
	UCF_CombatDataAsset* CombatDataAsset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	bool bCanAttack = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	bool bCanAirAttack = true;

	void TryAttack();
	
	bool IsAnyMontagePlaying() const;
	
	bool IsAnyCombatMontagePlaying(const UAnimMontage* MontageToIgnore = nullptr) const;

	FCombatMontageStateChanged OnCombatMontageStateChanged;
	
	void ResetDetectedPawns();

	bool CanAttack() const { return bCanAttack; }

	bool CanAirAttack() const { return bCanAirAttack; }
	
	void DetectHit(FAttackInfo AttackInfo);
	void SetChainStatus(bool bChainStatus);
	void HandleOwnerLanded();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<ACF_CombatPlayerCharacter> OwnerCharacter;

	UPROPERTY(Transient)
	TArray<TObjectPtr<APawn>> HitPawns;

	int32 CurrentGroundAttackIndex = 0;
	int32 CurrentAirAttackIndex = 0;

	void GetOwnerCharacter();

	void SubscribeAttackMontageEnded(UAnimMontage* AttackMontage);
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	bool CanStartAttack(EAttackType AttackType) const;
	bool TryStartAttack(EAttackType AttackType);
	void ResetComboProgress();

	void RequestCombatRotation();

	
	void HandleDetectedPawns(const TArray<APawn*>& NewlyDetectedPawns, const FAttackInfo& AttackInfo);
};
