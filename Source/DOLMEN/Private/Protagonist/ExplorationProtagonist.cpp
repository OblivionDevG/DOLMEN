// Fill out your copyright notice in the Description page of Project Settings.
#include "Protagonist/ExplorationProtagonist.h"
#include "Components/BoxComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "TimerManager.h"
#include "Enemy/EnemyExploration.h"
#include "DolmenGameInstance/DolmenGameInstance.h"
#include "EnhancedInputSubsystems.h"

AExplorationProtagonist::AExplorationProtagonist()
{
    DetectionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DetectionBox"));
    DetectionBox->SetupAttachment(GetRootComponent());
    DetectionBox->SetBoxExtent(FVector(60.0f, 60.0f, 60.0f));
    DetectionBox->SetRelativeLocation(FVector(150.0f, 0.0f, 0.0f));
    DetectionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    DetectionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    DetectionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    DetectionBox->SetGenerateOverlapEvents(true);
    EnemyToDetect = nullptr;
}

void AExplorationProtagonist::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(exAttack, ETriggerEvent::Started, this, &AExplorationProtagonist::ActivarColission);
        // Jumping
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

        // Moving
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AExplorationProtagonist::Move);

        // Looking
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AExplorationProtagonist::Look);
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
    }    
    
}
void AExplorationProtagonist::NotifyControllerChanged()
{
    Super::NotifyControllerChanged();

    // Add Input Mapping Context
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(ExplorationContext, 0);
        }
    }
}
void AExplorationProtagonist::Move(const FInputActionValue& Value)
{
    // input is a Vector2D
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // find out which way is forward
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        // get forward vector
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
        // get right vector 
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // add movement 
        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AExplorationProtagonist::Look(const FInputActionValue& Value)
{
    // input is a Vector2D
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // add yaw and pitch input to controller
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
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

//  1 ACTIVAR O DESACTIVAR COLISSION
void AExplorationProtagonist::ActivarColission()
{
    EnemyToDetect = nullptr;

    // Activar primero la detección
    DetectionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    UE_LOG(LogTemp, Warning, TEXT("DetectionBox activada"));

    // Reproducir animación
    ReproducirAnimacionAtaqueEx();

    // Bloquear movimiento y cámara
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        PlayerController->SetIgnoreMoveInput(true);
        PlayerController->SetIgnoreLookInput(true);
    }

    GetWorldTimerManager().SetTimer(
        DeteccionBoxTimer,
        this,
        &AExplorationProtagonist::DesactivarColission,
        1.0f,
        false
    );
}

void AExplorationProtagonist::DesactivarColission()
{
    // Bloquear movimiento y cámara
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        PlayerController->SetIgnoreMoveInput(false);
        PlayerController->SetIgnoreLookInput(false);
    }       
    DetectionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    UE_LOG(LogTemp, Warning, TEXT("Detección desactivada"));
}


/**2.Función que ejecuta la función OnDetectionBeginOverlap declarada en .h con sus respectivos parámetros*/
void AExplorationProtagonist::OnDetectionBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT("BEGIN OVERLAP EJECUTADO"));

    UE_LOG(LogTemp, Warning, TEXT("Actor detectado: %s"), *GetNameSafe(OtherActor));

    AEnemyExploration* DetectedEnemy = Cast<AEnemyExploration>(OtherActor);

    if (!IsValid(DetectedEnemy))
    {   
        UE_LOG(LogTemp, Warning, TEXT("El actor no es un AEnemyCharacter"));
        return;
    }

    EnemyToDetect = DetectedEnemy;

    UE_LOG(LogTemp, Warning, TEXT("REFERENCIA GUARDADA: %s"), *GetNameSafe(EnemyToDetect));

    EnemyToDetect->RecibirAtaque(this);

    if (UDolmenGameInstance* GI = Cast<UDolmenGameInstance>(GetGameInstance()))
    {
        GI->SetPlayerPriority();
        //GI->CargarMapaBatalla(); ESTO YA SE EJECUTA EN EL BP EVENT GRAPH DEL PROTAGONISTA AL FINAL DE REPRODUCIR ANIMACIÓN DE ATAQUE
    }
}


/**3.Función que vuelve a poner el puntero como nullptr si no hay ningún enemigo en la UBoxComponent */
void AExplorationProtagonist::OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor == EnemyToDetect)
    {
        UE_LOG(LogTemp, Warning, TEXT("Enemigo fuera del rango"));
  
    }
}
#pragma endregion

