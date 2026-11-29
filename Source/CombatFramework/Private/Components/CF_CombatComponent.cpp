// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/CF_CombatComponent.h"

#include "CF_CombatDataAsset.h"
#include "Characters/CF_CombatPlayerCharacter.h"
#include "Components/CF_CombatCharacterMovementComponent.h"
#include "DrawDebugHelpers.h"
#include "Characters/CF_CombatEnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/CF_Damageable.h"
#include "Utils/CF_UtilsBlueprintLibrary.h"

UCF_CombatComponent::UCF_CombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCF_CombatComponent::BeginPlay()
{
	Super::BeginPlay();

	GetOwnerCharacter();
}

void UCF_CombatComponent::DetectHit(FAttackInfo AttackInfo)
{
	if (!IsValid(OwnerCharacter) || !IsValid(OwnerCharacter->GetMesh())) return;
	if (AttackInfo.AttackRadius <= 0.0f) return;

	USkeletalMeshComponent* CharacterMesh = OwnerCharacter->GetMesh();
	if (!CharacterMesh->DoesSocketExist(AttackInfo.StartSocketName) ||
		!CharacterMesh->DoesSocketExist(AttackInfo.EndSocketName))
		return;

	const FVector Start = CharacterMesh->GetSocketLocation(AttackInfo.StartSocketName);
	const FVector End = CharacterMesh->GetSocketLocation(AttackInfo.EndSocketName);
	const FCollisionShape AttackShape = FCollisionShape::MakeSphere(AttackInfo.AttackRadius);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CombatAttackSweep), false, OwnerCharacter);
	UWorld* World = GetWorld();
	if (!World) return;

	const FVector TraceCenter = (Start + End) * 0.5f;
	const FVector TraceDirection = End - Start;
	const float TraceLength = TraceDirection.Size();
	const FQuat TraceRotation = TraceLength > UE_SMALL_NUMBER
		                            ? FRotationMatrix::MakeFromZ(TraceDirection / TraceLength).ToQuat()
		                            : FQuat::Identity;
	DrawDebugCapsule(World, TraceCenter, TraceLength * 0.5f + AttackInfo.AttackRadius, AttackInfo.AttackRadius,
	                 TraceRotation, FColor::Red, false, 0.05f, 0, 1.5f);

	TArray<FHitResult> HitResults;
	if (!World->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, ECC_Pawn, AttackShape, QueryParams))
		return;

	TArray<APawn*> NewlyDetectedPawns;
	for (const FHitResult& HitResult : HitResults)
	{
		APawn* HitPawn = Cast<APawn>(HitResult.GetActor());
		if (!IsValid(HitPawn) || HitPawn == OwnerCharacter || HitPawns.Contains(HitPawn)) continue;

		HitPawns.Add(HitPawn);
		NewlyDetectedPawns.Add(HitPawn);
	}

	if (!NewlyDetectedPawns.IsEmpty())
	{
		HandleDetectedPawns(NewlyDetectedPawns, AttackInfo);
	}
}

void UCF_CombatComponent::ResetDetectedPawns()
{
	HitPawns.Reset();
}

void UCF_CombatComponent::TryAttack()
{
	if (!IsValid(OwnerCharacter) || !IsValid(CombatDataAsset)) return;

	const UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement();
	if (!IsValid(MovementComponent)) return;

	if (MovementComponent->IsFalling())
	{
		TryStartAttack(EAttackType::AirAttack);
	}
	else if (MovementComponent->IsMovingOnGround())
	{
		TryStartAttack(EAttackType::GroundAttack);
	}
}

bool UCF_CombatComponent::CanStartAttack(EAttackType AttackType) const
{
	switch (AttackType)
	{
	case EAttackType::GroundAttack:
		return bCanAttack;
	case EAttackType::AirAttack:
		return bCanAirAttack;
	default:
		return false;
	}
}

void UCF_CombatComponent::RequestCombatRotation()
{
	FVector AttackDirection = OwnerCharacter->GetLastMovementInputVector();
	if (AttackDirection.IsNearlyZero())
	{
		AttackDirection = OwnerCharacter->GetActorForwardVector();
	}

	if (UCF_CombatCharacterMovementComponent* MovementComponent =
		Cast<UCF_CombatCharacterMovementComponent>(OwnerCharacter->GetCharacterMovement()))
	{
		MovementComponent->RequestCombatFacingDirection(AttackDirection);
	}
}

bool UCF_CombatComponent::TryStartAttack(EAttackType AttackType)
{
	if (!IsValid(OwnerCharacter) || !IsValid(CombatDataAsset) || !CanStartAttack(AttackType)) return false;

	const TArray<UAnimMontage*>* AttackMontages = nullptr;
	int32* AttackIndex = nullptr;
	switch (AttackType)
	{
	case EAttackType::GroundAttack:
		AttackMontages = &CombatDataAsset->GroundAttackMontages;
		AttackIndex = &CurrentGroundAttackIndex;
		break;
	case EAttackType::AirAttack:
		AttackMontages = &CombatDataAsset->AirAttackMontages;
		AttackIndex = &CurrentAirAttackIndex;
		break;
	default:
		return false;
	}

	if (!AttackMontages->IsValidIndex(*AttackIndex)) return false;
	UAnimMontage* AttackMontage = (*AttackMontages)[*AttackIndex];
	if (!IsValid(AttackMontage)) return false;

	const float MontageDuration = OwnerCharacter->PlayAnimMontage(AttackMontage);
	if (MontageDuration <= 0.0f) return false;

	OnCombatMontageStateChanged.Broadcast(true);

	RequestCombatRotation();

	switch (AttackType)
	{
	case EAttackType::GroundAttack:
		bCanAttack = false;
		break;
	case EAttackType::AirAttack:
		bCanAirAttack = false;
		break;
	}

	SubscribeAttackMontageEnded(AttackMontage);
	*AttackIndex = (*AttackIndex + 1) % AttackMontages->Num();

	return true;
}

void UCF_CombatComponent::HandleOwnerLanded()
{
	if (IsValid(OwnerCharacter))
	{
		if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
		{
			if (AnimInstance->IsAnyMontagePlaying())
			{
				AnimInstance->Montage_Stop(0.15f, AnimInstance->GetCurrentActiveMontage());
			}
		}
	}

	bCanAirAttack = true;
	bCanAttack = true;
	ResetComboProgress();
}

void UCF_CombatComponent::HandleDetectedPawns(const TArray<APawn*>& NewlyDetectedPawns, const FAttackInfo& AttackInfo)
{
	for (APawn* HitPawn : NewlyDetectedPawns)
	{
		if (!IsValid(HitPawn)) continue;
		
		ACF_CombatEnemyCharacter* EnemyCharacter = Cast<ACF_CombatEnemyCharacter>(HitPawn);
		if (!IsValid(EnemyCharacter)) continue;
		
		if (EnemyCharacter->Implements<UCF_Damageable>())
		{
			if (ICF_Damageable* DamageableInterface = Cast<ICF_Damageable>(EnemyCharacter))
			{
				DamageableInterface->TakeDamage(AttackInfo.DamageAmount, OwnerCharacter);
			}
		}
	}
}

bool UCF_CombatComponent::IsAnyMontagePlaying() const
{
	if (!IsValid(OwnerCharacter)) return false;

	if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
	{
		return AnimInstance->IsAnyMontagePlaying();
	}

	return false;
}

bool UCF_CombatComponent::IsAnyCombatMontagePlaying(const UAnimMontage* MontageToIgnore) const
{
	if (!IsValid(OwnerCharacter) || !IsValid(CombatDataAsset)) return false;

	USkeletalMeshComponent* CharacterMesh = OwnerCharacter->GetMesh();
	if (!IsValid(CharacterMesh)) return false;

	UAnimInstance* AnimInstance = CharacterMesh->GetAnimInstance();
	if (!IsValid(AnimInstance)) return false;

	const auto IsAnyMontagePlaying = [AnimInstance, MontageToIgnore](const TArray<UAnimMontage*>& Montages)
	{
		for (const UAnimMontage* Montage : Montages)
		{
			if (IsValid(Montage) && Montage != MontageToIgnore && AnimInstance->Montage_IsPlaying(Montage))
			{
				return true;
			}
		}

		return false;
	};

	return IsAnyMontagePlaying(CombatDataAsset->GroundAttackMontages) ||
		IsAnyMontagePlaying(CombatDataAsset->AirAttackMontages);
}

void UCF_CombatComponent::SetChainStatus(bool bChainStatus)
{
	bCanAttack = bChainStatus;
}

void UCF_CombatComponent::SubscribeAttackMontageEnded(UAnimMontage* AttackMontage)
{
	UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
	if (!AttackMontage || !AnimInstance) return;

	FOnMontageEnded EndDelegate;
	EndDelegate.BindUObject(this, &UCF_CombatComponent::OnAttackMontageEnded);
	AnimInstance->Montage_SetEndDelegate(EndDelegate, AttackMontage);
}

void UCF_CombatComponent::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	const bool bCombatMontageStillPlaying = IsAnyCombatMontagePlaying(Montage);
	OnCombatMontageStateChanged.Broadcast(bCombatMontageStillPlaying);
	if (bInterrupted) return;

	UE_LOG(LogTemp, Warning, TEXT("Attack montage ended"));
	bCanAttack = true;
	ResetComboProgress();
}

void UCF_CombatComponent::GetOwnerCharacter()
{
	ACF_CombatPlayerCharacter* Character = Cast<ACF_CombatPlayerCharacter>(GetOwner());
	if (!Character) return;

	OwnerCharacter = Character;
}

void UCF_CombatComponent::ResetComboProgress()
{
	CurrentGroundAttackIndex = 0;
	CurrentAirAttackIndex = 0;
}
