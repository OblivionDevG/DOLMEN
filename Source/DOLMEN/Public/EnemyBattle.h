// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacter.h"
#include "EnemyBattle.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnEnemyHealthChanged,
	float, CurrentHP,
	float, MaxHP
);


UCLASS()
class DOLMEN_API AEnemyBattle : public AEnemyCharacter
{
	GENERATED_BODY()
	
	virtual void BeginPlay() override;
	
	
	
public:
	
	
	/**UPROPERTYS STATS DEL ENEMIGO**/
	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Battle Default Enemy Stats")
	float MaxHP = 100;
	
	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Battle Default Enemy Stats")
	float ActualHP = 100;
	
	/**RECIBIR DAÑO**/
	UFUNCTION(BlueprintCallable, Category = "BattleRPGFunctionsCallables")
	void RecibirDanio(float Cantidad);
	UFUNCTION(BlueprintImplementableEvent, Category = "BattleRPGFunctionsCallables")
	void ReproducirAnimacionDanioMorir();
	UFUNCTION(BlueprintCallable, Category = "BattleRPGFunctionsCallables")
	void MorirYDesturirActor();
	UPROPERTY(BlueprintReadWrite, Category = "BattleRPGVariables")
	bool EstaMuerto = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Animation")
	TObjectPtr<UAnimMontage> HitBattleMontage;
	
};
