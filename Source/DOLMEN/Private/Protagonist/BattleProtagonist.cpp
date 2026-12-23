// Fill out your copyright notice in the Description page of Project Settings.

#include "Protagonist/BattleProtagonist.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Enemy/EnemyBattle.h"
#include "Kismet/GameplayStatics.h"
#include "InputAction.h"


void ABattleProtagonist::BeginPlay()
{
	Super::BeginPlay();

	ActualHPProtagonist = MaxHPProtagonist;

	TArray<AActor*> EnemigosEncontrados;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),AEnemyBattle::StaticClass(),EnemigosEncontrados
	);

	for (AActor* Enemigo : EnemigosEncontrados)
	{
		AEnemyBattle* EnemigoEncontrado =Cast<AEnemyBattle>(Enemigo);

		if (IsValid(EnemigoEncontrado))
		{
			EnemigosEnCombate.Add(EnemigoEncontrado);
		}
	}
	// Seleccionar inicialmente el primer enemigo
	if (EnemigosEnCombate.Num() > 0)
	{
		EnemyTarget = EnemigosEnCombate[0];
	}
}

void ABattleProtagonist::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(BattleMappingContext, 0);
		}
	}
}
void ABattleProtagonist::SetupPlayerInputComponent(UInputComponent* BattleInputComponent)
{
	Super::SetupPlayerInputComponent(BattleInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(BattleInputComponent))
	{
		//Attack RPG
		EnhancedInputComponent -> BindAction(AttackRPG, ETriggerEvent::Started, this, &ABattleProtagonist::AttackRPGFunction);
		
		//Block RPG
		EnhancedInputComponent -> BindAction(BlockRPG, ETriggerEvent::Started, this, &ABattleProtagonist::BlockRPGFunction);
		
		//Item RPG
		EnhancedInputComponent -> BindAction(ItemRPG, ETriggerEvent::Started, this, &ABattleProtagonist::ItemRPGFunction);
		
		//Especial RPG
		EnhancedInputComponent -> BindAction(EspecialRPG, ETriggerEvent::Started, this, &ABattleProtagonist::EspecialRPGFunction);
		
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}  
	
}


/**Atacar y restar vida funciones**/
void ABattleProtagonist::AttackRPGFunction()
{
	if (!IsValid(EnemyTarget))
	{
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("AttackRPG"));
	AttackRestarVida();
	RequestBasicAttack(EnemyTarget);
}
void ABattleProtagonist::AttackRestarVida()
{
	if (!IsValid(EnemyTarget))
	{
		return;
	}

	const int32 Danio = 10.0f;

	EnemyTarget->RecibirDanio(Danio);
}



void ABattleProtagonist::BlockRPGFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("BlockRPG"));
}
void ABattleProtagonist::ItemRPGFunction()
{
	UE_LOG(LogTemp, Warning, TEXT("BlockRPG"));
}
void ABattleProtagonist::EspecialRPGFunction()

{
	UE_LOG(LogTemp, Warning, TEXT("BlockRPG"));
}
