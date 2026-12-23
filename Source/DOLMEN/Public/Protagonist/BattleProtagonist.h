// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Parent/ProtagonistCharacter.h"
#include "BattleProtagonist.generated.h"

/**
 * 
 */
class AEnemyBattle;
UCLASS()

class DOLMEN_API ABattleProtagonist : public AProtagonistCharacter
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	
protected:
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* BattleInputComponent) override;
	
	
	/**Input Mapping Context*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* BattleMappingContext;
	
	/**Attack Action provisional*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AttackRPG;
	
	/**Block Action Provisional*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* BlockRPG;
	
	/**Item Action Provisional*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ItemRPG;
	
	/**Especial Action*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EspecialRPG;
	
	/**UFUNCTIONS BATTLE LLAMABLES DESDE BLUEPRINT*/
	UFUNCTION(BlueprintCallable, Category = BattleRPGFunctionsCallables)
	void BlockRPGFunction();
	UFUNCTION(BlueprintCallable, Category = BattleRPGFunctionsCallables)
	void AttackRPGFunction();
	UFUNCTION(BlueprintCallable, Category = BattleRPGFunctionsCallables)
	void ItemRPGFunction();
	UFUNCTION(BlueprintCallable, Category = BattleRPGFunctionsCallables)
	void EspecialRPGFunction();
	
	/**UFUNCTION DE AttackRPGFunction*/
	UFUNCTION(BlueprintCallable, Category = BattleRPGFunctionsCallables)
	void AttackRestarVida();
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = EnemigosEnBatalla)
	TArray<AEnemyBattle*> EnemigosEnCombate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = EnemigosEnBatalla)
	AEnemyBattle* EnemyTarget;
	/** Solicitar la ejecución del ataque básico */
	UFUNCTION(BlueprintImplementableEvent, Category = "Battle|Actions")
	void RequestBasicAttack(AEnemyBattle* TargetEnemy);
	
	
	/**UPROPERTYS STATS DEL JUGADOR**/
	UPROPERTY(BlueprintReadWrite, Category = "Battle Defualt Protagonist Stats")
	int32 MaxHPProtagonist = 100;
	
	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Battle Default Stats")
	int32 ActualHPProtagonist = 100;
	
	
};
