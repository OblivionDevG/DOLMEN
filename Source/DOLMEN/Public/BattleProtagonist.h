// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DOLMEN/DOLMENCharacter.h"
#include "BattleProtagonist.generated.h"

/**
 * 
 */
UCLASS()
class DOLMEN_API ABattleProtagonist : public ADOLMENCharacter
{
	GENERATED_BODY()
	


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
};
