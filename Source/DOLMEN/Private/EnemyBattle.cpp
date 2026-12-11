// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBattle.h"

void AEnemyBattle::BeginPlay()
{
	Super::BeginPlay();
	
	ActualHP = MaxHP;
}

void AEnemyBattle::RecibirDanio(float Cantidad)
{
	if (Cantidad <= 0.0f || ActualHP <= 0)
	{
		return;
	}

	ActualHP = FMath::Max(0, ActualHP - Cantidad);

	UE_LOG(LogTemp, Warning,
		TEXT("HP restante del enemigo: %d"), ActualHP);
}