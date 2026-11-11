// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimNotifies/States/Combat/CF_TriggerAttackState.h"

#include "Characters/CF_CombatPlayerCharacter.h"

void UCF_TriggerAttackState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                         float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!IsValid(MeshComp)) return;

	ACF_CombatPlayerCharacter* OwnerCharacter = Cast<ACF_CombatPlayerCharacter>(MeshComp->GetOwner());
	if (!IsValid(OwnerCharacter)) return;

	UCF_CombatComponent* CombatComponent = OwnerCharacter->GetCombatComponent();
	if (!IsValid(CombatComponent)) return;

	CombatComponent->ResetDetectedPawns();
}

void UCF_TriggerAttackState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                       float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!IsValid(MeshComp)) return;

	ACF_CombatPlayerCharacter* OwnerCharacter = Cast<ACF_CombatPlayerCharacter>(MeshComp->GetOwner());
	if (!IsValid(OwnerCharacter)) return;

	UCF_CombatComponent* CombatComponent = OwnerCharacter->GetCombatComponent();
	if (!IsValid(CombatComponent)) return;

	CombatComponent->DetectHit(AttackInfo);
}
