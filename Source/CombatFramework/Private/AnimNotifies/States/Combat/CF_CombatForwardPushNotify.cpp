// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/States/Combat/CF_CombatForwardPushNotify.h"

#include "Characters/CF_CombatPlayerCharacter.h"
#include "Components/CF_CombatCharacterMovementComponent.h"

class ACF_CombatPlayerCharacter;

void UCF_CombatForwardPushNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                         const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp)) return;

	ACF_CombatPlayerCharacter* OwnerCharacter = Cast<ACF_CombatPlayerCharacter>(MeshComp->GetOwner());
	if (!IsValid(OwnerCharacter)) return;


	if (UCF_CombatCharacterMovementComponent* MovementComponent =
		Cast<UCF_CombatCharacterMovementComponent>(OwnerCharacter->GetCharacterMovement()))
	{
		FVector AttackDirection = OwnerCharacter->GetLastMovementInputVector();
		if (AttackDirection.IsNearlyZero())
		{
			AttackDirection = OwnerCharacter->GetActorForwardVector();
		}
		MovementComponent->RequestCharacterCombatForwardPush(AttackDirection);
	}
}
