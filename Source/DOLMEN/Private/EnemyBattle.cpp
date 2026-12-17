// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBattle.h"

void AEnemyBattle::BeginPlay()
{
	Super::BeginPlay();

	ActualHP = MaxHP;
}

/** Atacar y restar vida funciones **/

void AEnemyBattle::RecibirDanio(int32 Cantidad)
{
	if (Cantidad <= 0 || EstaMuerto)
	{
		return;
	}

	// 1. Restar vida
	ActualHP = FMath::Clamp(ActualHP - Cantidad, 0, MaxHP);

	UE_LOG(LogTemp, Warning,
		TEXT("HP restante del enemigo: %d"), ActualHP);

	// 2. Comprobar si ha muerto
	if (ActualHP <= 0)
	{
		EstaMuerto = true;
		ReproducirAnimacionDanioMorir();
		return;
	}

	// 3. Si sigue vivo, actualizar la barra
	ReproducirAnimacionDanioMorir();

	// 4. Reproducir Hit Reaction
	if (IsValid(GetMesh()))
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		if (IsValid(AnimInstance) && IsValid(HitBattleMontage))
		{
			AnimInstance->Montage_Play(HitBattleMontage);

			UE_LOG(LogTemp, Warning,
				TEXT("Reproduciendo Hit Reaction"));
		}
	}
}

void AEnemyBattle::MorirYDesturirActor()
{
	if (EstaMuerto)
	{
		Destroy();
	}
}