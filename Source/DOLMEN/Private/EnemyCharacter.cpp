// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"	
#include "DolmenGameInstance.h"
#include "Kismet/GameplayStatics.h"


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
	SphereCollisionEnemy->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereCollisionEnemy->SetCollisionObjectType(ECC_WorldDynamic);
	SphereCollisionEnemy->SetCollisionResponseToAllChannels(ECR_Ignore);
	SphereCollisionEnemy->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SphereCollisionEnemy->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	SphereCollisionEnemy->OnComponentBeginOverlap. AddDynamic(this, &AEnemyCharacter::OnDetectionBeginOverlap);
	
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
#pragma region IniciarCombateFunction
/**Inicia el combate dando VENTAJA AL ENEMIGO EN EL PRIMER TURNO */
void AEnemyCharacter::IniciarCombateEnemigo()
{
	UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
	//Ejecutar función en el GameInstance de asignar prioridad de ataque al enemigo (this) y luego carga el mapa
	UDolmenGameInstance* GI = Cast<UDolmenGameInstance>(GetGameInstance());
	if (IsValid(GI))
	{
		GI->SetEnemyPriority();
		UGameplayStatics::OpenLevel(this, FName("BattleMap"));
	}
}		

void AEnemyCharacter::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AExplorationProtagonist* DetectedProtagonist= Cast<AExplorationProtagonist>(OtherActor);
    
	if (DetectedProtagonist)
	{
		ExplorationCharacter = DetectedProtagonist;

		UE_LOG(LogTemp, Warning, TEXT("Enemigo detectado"));
		
		IniciarCombateEnemigo();
		
	}
}
#pragma endregion