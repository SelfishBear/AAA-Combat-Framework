// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/CF_DynamicCameraComponent.h"

#include "Characters/CF_CombatEnemyCharacter.h"
#include "Characters/CF_CombatPlayerCharacter.h"
#include "Components/CF_CombatCharacterMovementComponent.h"
#include "Components/CF_CombatComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetMathLibrary.h"

UCF_DynamicCameraComponent::UCF_DynamicCameraComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UCF_DynamicCameraComponent::BeginPlay()
{
	Super::BeginPlay();
	CacheData();
}

void UCF_DynamicCameraComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                               FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	PerformCameraLock();
}

void UCF_DynamicCameraComponent::CacheData()
{
	CacheOwnerCharacter();
	CacheCharacterCamera();
	CacheCharacterMovement();
	CacheCombatComponent();
}

void UCF_DynamicCameraComponent::CacheOwnerCharacter()
{
	ACF_CombatPlayerCharacter* PlayerCharacter = Cast<ACF_CombatPlayerCharacter>(GetOwner());
	if (!IsValid(PlayerCharacter)) return;

	OwnerCharacter = PlayerCharacter;
}

void UCF_DynamicCameraComponent::CacheCharacterCamera()
{
	if (!IsValid(OwnerCharacter)) return;

	MainCamera = OwnerCharacter->GetCameraComponent();
}

void UCF_DynamicCameraComponent::CacheCharacterMovement()
{
	if (!IsValid(OwnerCharacter)) return;

	UCF_CombatCharacterMovementComponent* CombatCharacterMovementComponent = OwnerCharacter->GetCombatMovementComponent();
	if (!IsValid(CombatCharacterMovementComponent)) return;

	MovementComponent = CombatCharacterMovementComponent;
}

void UCF_DynamicCameraComponent::CacheCombatComponent()
{
	if (!IsValid(OwnerCharacter)) return;

	UCF_CombatComponent* CombatComponent = OwnerCharacter->GetCombatComponent();
	if (!IsValid(CombatComponent)) return;
	
	CharacterCombatComponent = CombatComponent;
}

void UCF_DynamicCameraComponent::SwitchCameraMode()
{
	if (CurrentCameraState == ECameraState::Free)
	{
		LockCamera();
	}
	else
	{
		UnlockCamera();
	}
}

bool UCF_DynamicCameraComponent::TryFindTargetToLockOn()
{
	UWorld* World = GetWorld();
	if (!IsValid(World) || !IsValid(OwnerCharacter)) return false;

	CurrentTarget = nullptr;
	TArray<FOverlapResult> Overlaps;
	const FCollisionShape Sphere = FCollisionShape::MakeSphere(TargetSearchRadius);
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(DynamicCameraTargetSearch), false, OwnerCharacter);

	if (World->OverlapMultiByChannel(
		Overlaps,
		OwnerCharacter->GetActorLocation(),
		FQuat::Identity,
		ECC_Pawn,
		Sphere,
		QueryParams))
	{
		for (const FOverlapResult& Overlap : Overlaps)
		{
			if (ACF_CombatEnemyCharacter* Enemy = Cast<ACF_CombatEnemyCharacter>(Overlap.GetActor()))
			{
				CurrentTarget = Enemy;
				return true;
			}
		}
	}
	return false;
}

void UCF_DynamicCameraComponent::LockCamera()
{
	if (!IsValid(OwnerCharacter) || !TryFindTargetToLockOn()) return;
	CurrentCameraState = ECameraState::Locked;
	MovementComponent->SetCanLook(false);
	MovementComponent->SetHasTarget(true, CurrentTarget);
}

void UCF_DynamicCameraComponent::UnlockCamera()
{
	CurrentCameraState = ECameraState::Free;
	MovementComponent->SetCanLook(true);
	MovementComponent->SetHasTarget(false, nullptr);
}

void UCF_DynamicCameraComponent::PerformCameraLock()
{
	if (CurrentCameraState != ECameraState::Locked || !IsValid(OwnerCharacter) || !IsValid(CurrentTarget)) return;

	UWorld* World = GetWorld();
	if (!World) return;

	APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!IsValid(PlayerController)) return;

	const FRotator CurrentControlRotation = PlayerController->GetControlRotation();
	FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(
		OwnerCharacter->GetActorLocation(),
		CurrentTarget->GetActorLocation());
	
	LookAtRotation.Pitch = 0.0f;
	
	const FRotator InterpolatedRotation = FMath::RInterpTo(
		CurrentControlRotation,
		LookAtRotation,
		World->GetDeltaSeconds(),
		CameraLockSpeed);

	FRotator NewControlRotation = CurrentControlRotation;
	NewControlRotation.Pitch = InterpolatedRotation.Pitch;
	NewControlRotation.Yaw = InterpolatedRotation.Yaw;
	PlayerController->SetControlRotation(NewControlRotation);
}
