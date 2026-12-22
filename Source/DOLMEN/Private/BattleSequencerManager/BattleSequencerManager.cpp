// Fill out your copyright notice in the Description page of Project Settings.
#include "BattleSequencerManager/BattleSequencerManager.h"
#include "LevelSequence.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "MovieSceneSequencePlaybackSettings.h"

ABattleSequencerManager::ABattleSequencerManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool ABattleSequencerManager::PrepareSequence(ULevelSequence* Sequence)
{
    if (!IsValid(Sequence) || !GetWorld())
    {
        return false;
    }

    // Tampoco sustituir una secuencia preparada que espera sus bindings.
    if (IsValid(SequencePlayer) && IsValid(SequenceActor))
    {
        return false;
    }

    ReleaseSequence(true);

    FMovieSceneSequencePlaybackSettings Settings;
    Settings.bAutoPlay = false;
    Settings.bPauseAtEnd = false;
    Settings.FinishCompletionStateOverride =
        EMovieSceneCompletionModeOverride::ForceRestoreState;

    ALevelSequenceActor* OutActor = nullptr;
    SequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
        this, Sequence, Settings, OutActor);
    SequenceActor = OutActor;

    if (!IsValid(SequencePlayer) || !IsValid(SequenceActor))
    {
        ReleaseSequence(true);
        UE_LOG(LogTemp, Warning, TEXT("No se pudo preparar %s"), *GetNameSafe(Sequence));
        return false;
    }

    SequencePlayer->OnFinished.AddDynamic(
        this, &ABattleSequencerManager::HandleSequenceFinished);
    SequencePlayer->OnStop.AddDynamic(
        this, &ABattleSequencerManager::HandleSequenceStopped);
    return true;
}

bool ABattleSequencerManager::PlayPreparedSequence()
{
    if (bIsSequencePlaying || !IsValid(SequencePlayer) || !IsValid(SequenceActor))
    {
        return false;
    }

    // Permitir eventos incluso en el primer fotograma.
    bIsSequencePlaying = true;
    SequencePlayer->Play();
    return true;
}

void ABattleSequencerManager::TriggerActionEffect(int32 ActionEffectIndex)
{
    if (bIsSequencePlaying && ActionEffectIndex >= 0)
    {
        OnActionEffect.Broadcast(ActionEffectIndex);
    }
}

void ABattleSequencerManager::HandleSequenceFinished()
{
    if (bIsSequencePlaying)
    {
        ReleaseSequence(false);
        OnBattleSequenceFinished.Broadcast();
    }
}

void ABattleSequencerManager::HandleSequenceStopped()
{
    CancelSequence();
}

void ABattleSequencerManager::CancelSequence()
{
    if (!SequencePlayer && !SequenceActor && !bIsSequencePlaying)
    {
        return;
    }

    ReleaseSequence(true);
    OnBattleSequenceCancelled.Broadcast();
}

void ABattleSequencerManager::ReleaseSequence(bool bStopPlayer)
{
    bIsSequencePlaying = false;

    if (IsValid(SequencePlayer))
    {
        // Desvincular antes de Stop para evitar una segunda cancelación.
        SequencePlayer->OnFinished.RemoveDynamic(
            this, &ABattleSequencerManager::HandleSequenceFinished);
        SequencePlayer->OnStop.RemoveDynamic(
            this, &ABattleSequencerManager::HandleSequenceStopped);

        if (bStopPlayer && (SequencePlayer->IsPlaying() || SequencePlayer->IsPaused()))
        {
            SequencePlayer->Stop();
        }
    }

    if (IsValid(SequenceActor))
    {
        SequenceActor->Destroy();
    }

    SequencePlayer = nullptr;
    SequenceActor = nullptr;
}

void ABattleSequencerManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    ReleaseSequence(true);
    Super::EndPlay(EndPlayReason);
}