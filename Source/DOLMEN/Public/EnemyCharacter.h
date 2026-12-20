// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class DOLMEN_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	// Constructor
	AEnemyCharacter();

	// Delegado de actualización de vida
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
		FOnEnemyHealthChanged,
		float, ActualHP,
		float, MaxHP
	);

protected:

	// Se ejecuta al comenzar el juego
	virtual void BeginPlay() override;

};