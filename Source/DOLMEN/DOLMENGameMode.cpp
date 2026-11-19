// Copyright Epic Games, Inc. All Rights Reserved.

#include "DOLMENGameMode.h"
#include "DOLMENCharacter.h"
#include "UObject/ConstructorHelpers.h"

ADOLMENGameMode::ADOLMENGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
