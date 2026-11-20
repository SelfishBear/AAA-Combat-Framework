// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatFramework/Public/Components/CF_CombatCharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Characters/CF_CombatPlayerCharacter.h"
#include "Components/CF_CombatComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/RootMotionSource.h"

UCF_CombatCharacterMovementComponent::UCF_CombatCharacterMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCF_CombatCharacterMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	CacheData();
}

void UCF_CombatCharacterMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                         FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	IsInFight();
}

void UCF_CombatCharacterMovementComponent::PhysicsRotation(float DeltaTime)
{
	if (!bHasCombatFacingTarget || !HasValidData())
	{
		Super::PhysicsRotation(DeltaTime);
		return;
	}
	
	const FRotator CurrentRotation = UpdatedComponent->GetComponentRotation();
	const float NewYaw = FMath::FixedTurn(CurrentRotation.Yaw, CombatTargetRotation.Yaw,
	                                      FMath::Max(MovementSettings.AttackRotationRate, 0.0f) * DeltaTime);
	const FRotator NewRotation(0.0f, NewYaw, 0.0f);
	MoveUpdatedComponent(FVector::ZeroVector, NewRotation, true);
	
	if (FMath::Abs(FMath::FindDeltaAngleDegrees(NewYaw, CombatTargetRotation.Yaw)) <= 0.1f)
	{
		bHasCombatFacingTarget = false;
	}
}

void UCF_CombatCharacterMovementComponent::CacheData()
{
	CacheCharacter();
	CacheCombatComponent();
}

void UCF_CombatCharacterMovementComponent::CacheCharacter()
{
	ACF_CombatPlayerCharacter* PlayerCharacter = Cast<ACF_CombatPlayerCharacter>(GetOwner());
	if (!IsValid(PlayerCharacter)) return;

	CombatPlayerCharacter = PlayerCharacter;
}

void UCF_CombatCharacterMovementComponent::CacheCombatComponent()
{
	if (!IsValid(CombatPlayerCharacter)) return;

	UCF_CombatComponent* CombatComp = CombatPlayerCharacter->GetCombatComponent();
	if (!IsValid(CombatComp)) return;

	CombatComponent = CombatComp;
}

bool UCF_CombatCharacterMovementComponent::IsInFight()
{
	if (!IsValid(CombatComponent)) return false;

	if (CombatComponent->IsAnyCombatMontagePlaying())
	{
		if (CurrentMovementState != EMovementState::Fighting)
		{
			bOrientRotationToMovement = false;
			SetMovementState(EMovementState::Fighting);
			Velocity = FVector::ZeroVector;
			StopMovementImmediately();
		}
		return true;
	}

	bOrientRotationToMovement = true;
	if (CurrentMovementState == EMovementState::Fighting)
	{
		SetMovementState(EMovementState::Walking);
	}

	return false;
}

void UCF_CombatCharacterMovementComponent::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (!GetController()) return;
	
	const FRotator ControlRotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0, ControlRotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	GetController()->GetCharacter()->AddMovementInput(ForwardDirection, MovementVector.Y);
	GetController()->GetCharacter()->AddMovementInput(RightDirection, MovementVector.X);
}

void UCF_CombatCharacterMovementComponent::Look(const FInputActionValue& Value)
{
	FVector2D LookVector = Value.Get<FVector2D>();

	if (!GetController()) return;

	GetController()->GetPawn()->AddControllerYawInput(-LookVector.X);
	GetController()->GetPawn()->AddControllerPitchInput(LookVector.Y);
}

void UCF_CombatCharacterMovementComponent::StartSprint()
{
	if (IsFalling()) return;
	SetMovementState(EMovementState::Sprinting);
}

void UCF_CombatCharacterMovementComponent::StopSprint()
{
	SetMovementState(EMovementState::Walking);
}

void UCF_CombatCharacterMovementComponent::RequestCombatFacingDirection(const FVector& Direction)
{
	FVector PlanarDirection = FVector(Direction.X, Direction.Y, 0.0f);
	if (PlanarDirection.IsNearlyZero()) return;

	PlanarDirection.Normalize();
	CombatTargetRotation = PlanarDirection.Rotation();
	CombatTargetRotation.Pitch = 0.0f;
	CombatTargetRotation.Roll = 0.0f;
	bHasCombatFacingTarget = true;
}

void UCF_CombatCharacterMovementComponent::RequestCharacterCombatForwardPush(const FVector& Direction)
{
	if (!HasValidData() || MovementSettings.FightForwardPushDistance <= 0.0f ||
		MovementSettings.FightForwardPushDuration <= 0.0f)
		return;

	FVector PlanarDirection(Direction.X, Direction.Y, 0.0f);
	if (PlanarDirection.IsNearlyZero()) return;
	PlanarDirection.Normalize();

	const FVector StartLocation = UpdatedComponent->GetComponentLocation();
	const FVector TargetLocation = StartLocation + PlanarDirection * MovementSettings.FightForwardPushDistance;

	TSharedPtr<FRootMotionSource_MoveToForce> ForwardPushSource = MakeShared<FRootMotionSource_MoveToForce>();
	ForwardPushSource->InstanceName = TEXT("CombatForwardPush");
	ForwardPushSource->Priority = 5;
	ForwardPushSource->AccumulateMode = ERootMotionAccumulateMode::Additive;
	ForwardPushSource->Duration = MovementSettings.FightForwardPushDuration;
	ForwardPushSource->StartLocation = StartLocation;
	ForwardPushSource->TargetLocation = TargetLocation;
	ForwardPushSource->bRestrictSpeedToExpected = true;

	ApplyRootMotionSource(ForwardPushSource);
}

void UCF_CombatCharacterMovementComponent::SetMovementState(EMovementState NewMovementState)
{
	CurrentMovementState = NewMovementState;

	switch (CurrentMovementState)
	{
	case EMovementState::Walking:
		MaxWalkSpeed = MovementSettings.WalkSpeed;
		break;
	case EMovementState::Sprinting:
		MaxWalkSpeed = MovementSettings.SprintSpeed;
		break;
	case EMovementState::Fighting:
		MaxWalkSpeed = MovementSettings.FightSpeed;
		break;
	default:
		break;
	}
}
