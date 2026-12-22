#include "Enemy/Parent/EnemyCharacter.h"
#include "Components/CapsuleComponent.h"


// Constructor
AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Configuración de la cápsula del enemigo
	GetCapsuleComponent()->SetCapsuleHalfHeight(218.0f);
	GetCapsuleComponent()->SetCapsuleRadius(116.0f);
}


// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
}