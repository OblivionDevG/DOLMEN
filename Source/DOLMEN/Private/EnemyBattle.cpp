// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBattle.h"

void AEnemyBattle::BeginPlay()
{
	Super::BeginPlay();
	ActualHP = MaxHP;
	
}
/**Atacar y restar vida funciones**/
void AEnemyBattle::RecibirDanio(float Cantidad)
{
	if (Cantidad <= 0.0f || EstaMuerto)
	{
		return;
	}

	ActualHP = FMath::Max(0, ActualHP - Cantidad);

	UE_LOG(LogTemp, Warning,TEXT("HP restante del enemigo: %d"), ActualHP);
	
	if (ActualHP >= 0.0f){
		// Comprobar que el Skeletal Mesh es válido
		if (!IsValid(GetMesh()))
		{
			UE_LOG(LogTemp, Error, TEXT("Skeletal Mesh no encontrado"));
			return;
		}
		// Obtener el AnimInstance del enemigo
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		// Comprobar que tenemos una instancia válida y un Montage asignado
		if (IsValid(AnimInstance) && IsValid(HitBattleMontage))
		{
			// Reproducir la animación de reacción
			AnimInstance->Montage_Play(HitBattleMontage);

			UE_LOG(LogTemp, Warning, TEXT("Reproduciendo Hit Reaction"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("No se pudo reproducir HitReactionMontage"));
		}
	}
	
	if (ActualHP <= 0.0f){
		EstaMuerto = true;	
		ReproducirAnimacionDanioMorir();
	}
}

void AEnemyBattle::MorirYDesturirActor()
{
	if (EstaMuerto)
	{
		
		Destroy();
	}
}