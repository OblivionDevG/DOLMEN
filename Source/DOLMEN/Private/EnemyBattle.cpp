// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBattle.h"

void AEnemyBattle::BeginPlay()
{
	Super::BeginPlay();

	ActualHP = MaxHP;
}

/** Atacar y restar vida funciones **/
void AEnemyBattle::RecibirDanio(float Cantidad)
{
	if (Cantidad <= 0.0f || EstaMuerto)
	{
		return;
	}

	// Reducir vida
	ActualHP = FMath::Clamp(ActualHP - Cantidad, 0.0f, MaxHP);

	UE_LOG(LogTemp, Warning, TEXT("HP restante del enemigo: %f"), ActualHP);
	
	// Comprobar si ha muerto
	if (ActualHP <= 0.0f)
	{
		EstaMuerto = true;
		ReproducirAnimacionDanioMorir();
		return;
	}

	// Reproducir animación de daño
	if (IsValid(GetMesh()))
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		if (IsValid(AnimInstance) && IsValid(HitBattleMontage))
		{
			AnimInstance->Montage_Play(HitBattleMontage);

			UE_LOG(LogTemp, Warning, TEXT("Reproduciendo Hit Reaction"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("No se pudo reproducir HitBattleMontage"));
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