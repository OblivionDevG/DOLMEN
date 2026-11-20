// Fill out your copyright notice in the Description page of Project Settings.
#include "ExplorationProtagonist.h"
#include "Components/BoxComponent.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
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

    DetectionBox->OnComponentBeginOverlap.AddDynamic(this, &AExplorationProtagonist::OnDetectionBeginOverlap);
    DetectionBox->OnComponentEndOverlap.AddDynamic(this, &AExplorationProtagonist::OnDetectionEndOverlap);
}

void AExplorationProtagonist::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    AEnemyCharacter* DetectedEnemy = Cast<AEnemyCharacter>(OtherActor);

    if (DetectedEnemy)
    {
        EnemyToDetect = DetectedEnemy;
        UE_LOG(LogTemp, Warning, TEXT("Enemigo detectado"));
    }
}

void AExplorationProtagonist::OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor == EnemyToDetect)
    {
        EnemyToDetect = nullptr;
        UE_LOG(LogTemp, Warning, TEXT("Enemigo fuera del rango"));
    }
}

void AExplorationProtagonist::DetectarEnemigos()
{
    if (IsValid(EnemyToDetect))
    {
        UE_LOG(LogTemp, Warning, TEXT("Iniciando combate"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No hay enemigos cerca"));
    }
}