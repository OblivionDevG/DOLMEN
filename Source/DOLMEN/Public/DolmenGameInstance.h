// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DolmenGameInstance.generated.h"

class AEnemyExploration;
/**
 * 
 */
UCLASS()
class DOLMEN_API UDolmenGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Priority Attack")
	void SetPlayerPriority();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Priority Attack")
	void SetEnemyPriority();
	
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable, Category = "Combat")
	void CargarMapaBatalla();
};
