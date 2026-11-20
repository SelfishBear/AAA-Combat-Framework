// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatFramework/Public/Characters/CF_CombatEnemyCharacter.h"

#include "Components/CF_HitReactionComponent.h"

ACF_CombatEnemyCharacter::ACF_CombatEnemyCharacter(const FObjectInitializer& ObjectInitializer) : Super(
	ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	HitReactionComponent = CreateDefaultSubobject<UCF_HitReactionComponent>(TEXT("HitReactionComponent"));
}

void ACF_CombatEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ACF_CombatEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACF_CombatEnemyCharacter::TakeDamage(float DamageAmount, AActor* DamageCauser)
{
	PerformHitReaction(DamageCauser);
}

void ACF_CombatEnemyCharacter::PerformHitReaction(AActor* DamageCauser)
{
	if (!IsValid(HitReactionComponent) || !IsValid(DamageCauser)) return;

	FVector DamageCauserLocation = DamageCauser->GetActorLocation();
	FVector EnemyLocation = GetActorLocation();
	ESide Side = UCF_UtilsBlueprintLibrary::GetSideFromVector(DamageCauserLocation, EnemyLocation);

	HitReactionComponent->PlayHitReaction(Side);
}
