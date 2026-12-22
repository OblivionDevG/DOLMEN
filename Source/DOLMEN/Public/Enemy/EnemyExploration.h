// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Parent/EnemyCharacter.h"
#include "EnemyExploration.generated.h"

class USphereComponent;
class AExplorationProtagonist;
class UAnimMontage;
class UPrimitiveComponent;

UCLASS()
class DOLMEN_API AEnemyExploration : public AEnemyCharacter
{
	GENERATED_BODY()

public:

	// Constructor
	AEnemyExploration();


protected:

	// Se ejecuta al comenzar el juego
	virtual void BeginPlay() override;


	/** COMPONENTES DE COLISIÓN */

	// Esfera de detección del enemigo
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<USphereComponent> SphereCollisionEnemy;


public:

	/** SISTEMA DE DETECCIÓN */

	// Referencia al protagonista de exploración
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	TObjectPtr<AExplorationProtagonist> ExplorationCharacter;

	// Detección del personaje principal para iniciar combate
	UFUNCTION()
	void OnDetectionBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);


	/** SISTEMA DE INICIO DE COMBATE */

	// Recibir ataque del personaje principal
	void RecibirAtaque(AExplorationProtagonist* Atacante);


	/** ANIMACIONES */

	// Animation Montage de reacción al recibir un ataque
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> HitReactionMontage;

};