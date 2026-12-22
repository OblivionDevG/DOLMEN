// Fill out your copyright notice in the Description page of Project Settings.
//NOTA IMPORTANTE: LAS FUNCIONES DE RESTAR VIDA DEL ENEMIGO SE ENCUENTRAN IMPLEMENTADAS EN EL BLEUPRINT, PARA MÁS INFORMACIÓN DOBLE CLICK EN LA FUNCIÓN DE TIPO IMPLEMENTABLE DESDE EL ARCHIVO .H 

#include "Enemy/EnemyBattle.h"

void AEnemyBattle::BeginPlay()
{
	Super::BeginPlay();

	ActualHP = MaxHP;
}



void AEnemyBattle::ReproducirAnimacionHitBattleMontage()
{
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