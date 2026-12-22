// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/EnemyExploration.h"
#include "Protagonist/ExplorationProtagonist.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DolmenGameInstance/DolmenGameInstance.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


#pragma region Constructor

// Constructor
AEnemyExploration::AEnemyExploration()
{
    // Creación de la Sphere Collision
    SphereCollisionEnemy = CreateDefaultSubobject<USphereComponent>(
        TEXT("SphereCollisionEnemy")
    );

    SphereCollisionEnemy->SetupAttachment(RootComponent);
    SphereCollisionEnemy->SetSphereRadius(250.0f);
    SphereCollisionEnemy->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    SphereCollisionEnemy->SetCollisionObjectType(ECC_WorldDynamic);
    SphereCollisionEnemy->SetCollisionResponseToAllChannels(ECR_Ignore);
    SphereCollisionEnemy->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    SphereCollisionEnemy->SetGenerateOverlapEvents(true);
}

#pragma endregion


#pragma region BeginPlay

// Called when the game starts or when spawned
void AEnemyExploration::BeginPlay()
{
    Super::BeginPlay();

    // Enlazar evento de detección del protagonista
    SphereCollisionEnemy->OnComponentBeginOverlap.AddDynamic(
        this,
        &AEnemyExploration::OnDetectionBeginOverlap
    );
}

#pragma endregion


#pragma region IniciarCombateFunction

/** Inicia el combate dando VENTAJA AL ENEMIGO EN EL PRIMER TURNO */
void AEnemyExploration::OnDetectionBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    // Comprobar si el actor detectado es el protagonista
    AExplorationProtagonist* DetectedProtagonist =
        Cast<AExplorationProtagonist>(OtherActor);

    if (!IsValid(DetectedProtagonist))
    {
        return;
    }

    // Guardar referencia al protagonista
    ExplorationCharacter = DetectedProtagonist;

    UE_LOG(LogTemp, Warning, TEXT("Protagonista detectado"));

    // Obtener GameInstance y asignarle un puntero
    UDolmenGameInstance* GI =
        Cast<UDolmenGameInstance>(GetGameInstance());

    if (!IsValid(GI))
    {
        UE_LOG(LogTemp, Error, TEXT("DolmenGameInstance no encontrado"));
        return;
    }

    // Establecer ventaja enemiga
    GI->SetEnemyPriority();
    GI->CargarMapaBatalla();
    UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
    
}

#pragma endregion


#pragma region RecibirAtaqueFunction

/** Recibir ataque del protagonista durante la exploración */
void AEnemyExploration::RecibirAtaque(
    AExplorationProtagonist* Atacante)
{
    if (!IsValid(Atacante))
    {
        return;
    }

    // Obtener AI Controller
    AAIController* AIController =
        Cast<AAIController>(GetController());

    if (!IsValid(AIController))
    {
        UE_LOG(LogTemp, Error, TEXT("AI Controller no encontrado"));
        return;
    }

    // Obtener Blackboard
    UBlackboardComponent* Blackboard =
        AIController->GetBlackboardComponent();

    if (!IsValid(Blackboard))
    {
        UE_LOG(LogTemp, Error, TEXT("Blackboard no encontrado"));
        return;
    }

    // Cambiar estado del enemigo
    Blackboard->SetValueAsBool(TEXT("CombateIniciado?"), true);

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
}

#pragma endregion