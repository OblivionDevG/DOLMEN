// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ExplorationProtagonist.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class USphereComponent;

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

	// Se ejecuta cada frame
	virtual void Tick(float DeltaTime) override;

	// Configuración de inputs
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	// Detección del personaje principal para iniciar combate
	UFUNCTION(BlueprintCallable)
	void IniciarCombateEnemigo();
	//On Detection Begin Overlapp
	UFUNCTION()
	void OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	AExplorationProtagonist* ExplorationCharacter;
};