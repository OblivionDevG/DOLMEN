// Fill out your copyright notice in the Description page of Project Settings.


#include "GameModes/DolmenGameModeBattle.h"
#include "UObject/ConstructorHelpers.h"



ADolmenGameModeBattle::ADolmenGameModeBattle()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(
        TEXT("/Game/ThirdPerson/Blueprints/BattleCharacter/BP_BattleCharacter")
    );
    if (PlayerPawnBPClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
}
