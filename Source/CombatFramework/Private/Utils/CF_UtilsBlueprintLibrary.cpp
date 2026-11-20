// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/CF_UtilsBlueprintLibrary.h"

ESide UCF_UtilsBlueprintLibrary::GetSideFromVector(const FVector& From, const FVector& To)
{
	FVector Direction = (To - From).GetSafeNormal();
	FVector Forward = FVector::ForwardVector;
	FVector Right = FVector::RightVector;

	float ForwardDot = FVector::DotProduct(Direction, Forward);
	float RightDot = FVector::DotProduct(Direction, Right);

	if (FMath::Abs(ForwardDot) > FMath::Abs(RightDot))
	{
		return ForwardDot > 0 ? ESide::Forward : ESide::Backward;
	}
	else
	{
		return RightDot > 0 ? ESide::Right : ESide::Left;
	}
}

FName UCF_UtilsBlueprintLibrary::GetSideName(ESide Side)
{
	switch (Side)
	{
	case ESide::Left:
		return FName("Left");
	case ESide::Right:
		return FName("Right");
	case ESide::Forward:
		return FName("Forward");
	case ESide::Backward:
		return FName("Backward");
	default:
		return FName("Unknown");
	}
}
