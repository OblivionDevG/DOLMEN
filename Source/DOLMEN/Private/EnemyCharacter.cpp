// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "ExplorationProtagonist.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "DolmenGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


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
void AEnemyCharacter::CargarMapaBatalla()
{
	
	UGameplayStatics::OpenLevel(this, FName("BattleMap"));   
	
	
}		

void AEnemyCharacter::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AExplorationProtagonist* DetectedProtagonist= Cast<AExplorationProtagonist>(OtherActor);
    
	if (!IsValid (DetectedProtagonist))
	{
	return;	
		
	}
	
	ExplorationCharacter = DetectedProtagonist;
	UE_LOG(LogTemp, Warning, TEXT("Enemigo detectado"));
	
	CargarMapaBatalla();
	
	//Obtener GameInstance y asignarle un puntero
	UDolmenGameInstance* GI = Cast<UDolmenGameInstance>(GetGameInstance());
	
	// ComprobarIniciar combate y cargar el mapa
	if (!IsValid(GI))
	{
		return;	
	}
	UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
	GI->SetEnemyPriority();
}


#pragma endregion

void AEnemyCharacter::RecibirAtaque(
	AExplorationProtagonist* Atacante)
{
	if (!IsValid(Atacante))
	{
		return;
	}

	// Obtener AI Controller
	AAIController* AIController =Cast<AAIController>(GetController());

	if (!IsValid(AIController))
	{
		UE_LOG(LogTemp, Error, TEXT("AI Controller no encontrado"));
		return;
	}

	// Obtener Blackboard
	UBlackboardComponent* Blackboard = AIController->GetBlackboardComponent();

	if (!IsValid(Blackboard))
	{
		UE_LOG(LogTemp, Error, TEXT("Blackboard no encontrado"));
		return;
	}

	// Cambiar estado del enemigo
	Blackboard->SetValueAsBool(TEXT("CombateIniciado?"),true
	);

	// Detener movimiento
	AIController->StopMovement();

	GetCharacterMovement()->StopMovementImmediately();

	UE_LOG(LogTemp, Warning, TEXT("Enemigo detenido: combate iniciado"));
	
	// Comprobar que el Skeletal Mesh es válido
	if (!IsValid(GetMesh()))
	{
		UE_LOG(LogTemp, Error, TEXT("Skeletal Mesh no encontrado"));
		return;
	}
	
	// Obtener el AnimInstance del enemigo
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	// Comprobar que tenemos una instancia válida y un Montage asignado
	if (IsValid(AnimInstance) && IsValid(HitReactionMontage))
	{
		// Reproducir la animación de reacción
		AnimInstance->Montage_Play(HitReactionMontage);

		UE_LOG(LogTemp, Warning, TEXT("Reproduciendo Hit Reaction"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No se pudo reproducir HitReactionMontage"));
	}
}