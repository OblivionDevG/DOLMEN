// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"	


// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent() ->SetCapsuleHalfHeight(218.0f);
	GetCapsuleComponent() ->SetCapsuleRadius(116.0f);
	//Creación de la Sphere Colission
	SphereCollisionEnemy = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollisionEnemy"));
	SphereCollisionEnemy->SetupAttachment(RootComponent);
	SphereCollisionEnemy->SetSphereRadius(250.0f);
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

