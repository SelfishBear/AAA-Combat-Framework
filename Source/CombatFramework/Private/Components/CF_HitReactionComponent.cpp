// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/CF_HitReactionComponent.h"

#include "Characters/CF_BaseCharacter.h"


UCF_HitReactionComponent::UCF_HitReactionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCF_HitReactionComponent::BeginPlay()
{
	Super::BeginPlay();
	GetOwnerCharacter();
}

void UCF_HitReactionComponent::GetOwnerCharacter()
{
	ACF_BaseCharacter* Character = Cast<ACF_BaseCharacter>(GetOwner());
	if (!Character) return;

	OwnerCharacter = Character;	
}

void UCF_HitReactionComponent::PlayHitReaction(ESide Side)
{
	if (!IsValid(OwnerCharacter)) return;

	UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
	if (!IsValid(AnimInstance) || !IsValid(HitReactionMontage)) return;
	
	OwnerCharacter->PlayAnimMontage(HitReactionMontage);
	
	UE_LOG(LogTemp, Warning, TEXT("Side: %s"), *UEnum::GetValueAsString(Side));

	switch (Side)
	{
	case ESide::Left:
		AnimInstance->Montage_JumpToSection(FName("Left"), HitReactionMontage);
		break;
	case ESide::Right:
		AnimInstance->Montage_JumpToSection(FName("Right"), HitReactionMontage);
		break;
	case ESide::Forward:
		AnimInstance->Montage_JumpToSection(FName("Forward"), HitReactionMontage);
		break;
	case ESide::Backward:
		AnimInstance->Montage_JumpToSection(FName("Backward"), HitReactionMontage);
		break;
	default:
		AnimInstance->Montage_JumpToSection(FName("Default"), HitReactionMontage);
		break;
	}
}



