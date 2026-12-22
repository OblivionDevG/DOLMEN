// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BattleSequencerManager.generated.h"

class ALevelSequenceActor;
class ULevelSequence;
class ULevelSequencePlayer;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDolmenActionEffect, int32, ActionEffectIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBattleSequenceFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDolmenSequenceCancelled);

UCLASS(Blueprintable)
class DOLMEN_API ABattleSequencerManager : public AActor
{
    GENERATED_BODY()

public:
    ABattleSequencerManager();

    // Reserva el gestor y crea la instancia sin iniciar la reproducción.
    UFUNCTION(BlueprintCallable, Category = "Battle Sequence")
    bool PrepareSequence(ULevelSequence* Sequence);

    UFUNCTION(BlueprintCallable, Category = "Battle Sequence")
    bool PlayPreparedSequence();

    UFUNCTION(BlueprintCallable, Category = "Battle Sequence")
    void CancelSequence();

    // Llamar desde el Event Track de la secuencia activa.
    UFUNCTION(BlueprintCallable, Category = "Battle Sequence")
    void TriggerActionEffect(int32 ActionEffectIndex);

    UFUNCTION(BlueprintPure, Category = "Battle Sequence")
    bool IsSequencePlaying() const { return bIsSequencePlaying; }

    UPROPERTY(BlueprintReadOnly, Transient, Category = "Battle Sequence")
    TObjectPtr<ULevelSequencePlayer> SequencePlayer;

    UPROPERTY(BlueprintReadOnly, Transient, Category = "Battle Sequence")
    TObjectPtr<ALevelSequenceActor> SequenceActor;

    UPROPERTY(BlueprintAssignable, Category = "Battle Sequence")
    FDolmenActionEffect OnActionEffect;

    UPROPERTY(BlueprintAssignable, Category = "Battle Sequence")
    FOnBattleSequenceFinished OnBattleSequenceFinished;

    UPROPERTY(BlueprintAssignable, Category = "Battle Sequence")
    FDolmenSequenceCancelled OnBattleSequenceCancelled;

protected:
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    bool bIsSequencePlaying = false;

    UFUNCTION()
    void HandleSequenceFinished();

    UFUNCTION()
    void HandleSequenceStopped();

    void ReleaseSequence(bool bStopPlayer);
};
