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

    // Evitar iniciar el combate dos veces
    if (Blackboard->GetValueAsBool(TEXT("CombateIniciado?")))
    {
        return;
    }

    // Obtener GameInstance
    UDolmenGameInstance* GI =
        Cast<UDolmenGameInstance>(GetGameInstance());

    if (!IsValid(GI))
    {
        UE_LOG(LogTemp, Error, TEXT("DolmenGameInstance no encontrado"));
        return;
    }

    // Establecer ventaja enemiga
    GI->SetEnemyPriority();

    // Asignar protagonista al Blackboard
    Blackboard->SetValueAsObject(
        TEXT("TargetProtagonistActor"),
        DetectedProtagonist
    );

    // Activar comportamiento de combate
    Blackboard->SetValueAsBool(TEXT("CombateIniciado?"), true);

    // Pendiente de trasladar al Behavior Tree
    // GI->CargarMapaBatalla();

    UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
}

#pragma endregion


#pragma region RecibirAtaqueFunction

/** Recibir ataque del protagonista durante la exploración */
#pragma region RecibirAtaqueFunction

/** Recibir ataque del protagonista durante la exploración */
void AEnemyExploration::RecibirAtaque(
    AExplorationProtagonist* Atacante)
{
    // Validar protagonista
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

    // Asignar protagonista como objetivo del enemigo
    Blackboard->SetValueAsObject(
        TEXT("TargetProtagonistActor"),
        Atacante
    );

    // Activar la rama de combate del Behavior Tree
    Blackboard->SetValueAsBool(
        TEXT("CombateIniciado?"),
        true
    );

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Ataque recibido de: %s"),
        *Atacante->GetName()
    );

    // Comprobar Skeletal Mesh
    if (!IsValid(GetMesh()))
    {
        return;
    }

    // Obtener AnimInstance
    UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

    // Reproducir animación de reacción al golpe
    if (IsValid(AnimInstance) && IsValid(HitReactionMontage))
    {
        AnimInstance->Montage_Play(HitReactionMontage);
    }
}

#pragma endregion