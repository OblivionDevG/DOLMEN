// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../DOLMENCharacter.h"
#include "ExplorationProtagonist.generated.h"

class UBoxComponent;
class UInputAction;
class UPrimitiveComponent;
class AEnemyCharacter;

UCLASS()
class DOLMEN_API AExplorationProtagonist : public ADOLMENCharacter
{
	GENERATED_BODY()

public:
	AExplorationProtagonist();
	void DetectarEnemigos();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void NotifyControllerChanged() override;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* ExplorationContext;
	
	/** JumpInput Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;
	
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
	
# pragma region DELCARACIONES DE DETECCION DE ENEMIGOS
	
	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputAction* exAttack;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "EnemyDetection")
	UBoxComponent* DetectionBox;

	UPROPERTY(BlueprintReadOnly)
	AEnemyCharacter* EnemyToDetect = nullptr;
	
	UFUNCTION()
	void OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	FTimerHandle DeteccionBoxTimer;
	
	UFUNCTION()
	void ActivarColission();
	
	UFUNCTION()
	void DesactivarColission();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Iniciando Comabte")
	void ReproducirAnimacionAtaqueEx();
	
	UFUNCTION(BlueprintCallable,Category= "Iniciando Combate")
	void CargarMapaDeBatalla();
	
#pragma endregion
};

