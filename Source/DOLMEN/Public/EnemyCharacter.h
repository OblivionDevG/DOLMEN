// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ExplorationProtagonist.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class USphereComponent;
class AExplorationProtagonist;
UCLASS()
class DOLMEN_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	// Constructor
	AEnemyCharacter();

protected:

	// Esfera de detección del enemigo
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<USphereComponent> SphereCollisionEnemy;

	// Se ejecuta al comenzar el juego
	virtual void BeginPlay() override;
	
	
	

public:

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnEnemyHealthChanged,
	float, ActualHP,
	float, MaxHP
);
	
	// Se ejecuta cada frame
	virtual void Tick(float DeltaTime) override;

	// Configuración de inputs
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	// Detección del personaje principal para iniciar combate
	UFUNCTION(BlueprintCallable)
	void CargarMapaBatalla();
	//On Detection Begin Overlapp
	UFUNCTION()
	void OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	AExplorationProtagonist* ExplorationCharacter;
	
	//Recibir ataque del personaje principal
	void RecibirAtaque(AExplorationProtagonist* Atacante);
	
	// Animation Montage de reacción al recibir un ataque
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> HitReactionMontage;
	
};