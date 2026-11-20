// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CF_Damageable.generated.h"

UINTERFACE()
class UCF_Damageable : public UInterface
{
	GENERATED_BODY()
};

class COMBATFRAMEWORK_API ICF_Damageable
{
	GENERATED_BODY()

public:
	virtual void TakeDamage(float DamageAmount, AActor* DamageCauser) = 0;
};
