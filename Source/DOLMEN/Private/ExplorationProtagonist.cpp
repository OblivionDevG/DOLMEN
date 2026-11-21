// Fill out your copyright notice in the Description page of Project Settings.
#include "ExplorationProtagonist.h"
#include "Components/BoxComponent.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyCharacter.h"

AExplorationProtagonist::AExplorationProtagonist()
{
    DetectionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DetectionBox"));
    DetectionBox->SetupAttachment(GetRootComponent());
    DetectionBox->SetBoxExtent(FVector(60.0f, 60.0f, 60.0f));
    DetectionBox->SetRelativeLocation(FVector(150.0f, 0.0f, 0.0f));
    DetectionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    DetectionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    DetectionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    DetectionBox->SetGenerateOverlapEvents(true);
    EnemyToDetect = nullptr;
}

void AExplorationProtagonist::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInput->BindAction(exAttack, ETriggerEvent::Started, this, &AExplorationProtagonist::DetectarEnemigos);
    }
}

void AExplorationProtagonist::BeginPlay()
{
    Super::BeginPlay();
#pragma region DETECCION DE ENEMIGOS
    DetectionBox->OnComponentBeginOverlap.AddDynamic(this, &AExplorationProtagonist::OnDetectionBeginOverlap);
    DetectionBox->OnComponentEndOverlap.AddDynamic(this, &AExplorationProtagonist::OnDetectionEndOverlap);
#pragma endregion    
}
#pragma region FUNCIONES PARA ATAQUE EXPLORACION
/**1.Función que Imprime que se está iniciando el combate y también carga el mapa con su indicador FName*/
void AExplorationProtagonist::DetectarEnemigos()
{
    if (IsValid(EnemyToDetect))
    {
        UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
        UGameplayStatics::OpenLevel(this, FName("BattleMap"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No hay enemigos cerca"));
    }
}
/**2.Función que ejecuta la función OnDetectionBeginOverlap declarada en .h con sus respectivos parámetros*/
void AExplorationProtagonist::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    AEnemyCharacter* DetectedEnemy = Cast<AEnemyCharacter>(OtherActor);

    if (DetectedEnemy)
    {
        EnemyToDetect = DetectedEnemy;
        UE_LOG(LogTemp, Warning, TEXT("Enemigo detectado"));
        DetectarEnemigos();
    }
}
/**3.Función que vuelve a poner el puntero como nullptr si no hay ningún enemigo en la UBoxComponent */
void AExplorationProtagonist::OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor == EnemyToDetect)
    {
        EnemyToDetect = nullptr;
        UE_LOG(LogTemp, Warning, TEXT("Enemigo fuera del rango"));
    }
}
#pragma endregion