/**
 * @file AudioManager.cpp
 * @brief Implements audio management functionality, including loading
 *        audio resources and playing background music and sound effects.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include "AudioManager.hpp"

AudioManager::AudioManager(MIX_Mixer* mixer) {
    this->mixer = mixer;
    
    setUpTrack(backgroundTrack, backgorundAudio, "../audio/backgroundMusic.mp3");

    SDL_PropertiesID properties = SDL_CreateProperties();
    if (!properties) {
        SDL_Log("Properties creation error: %s", SDL_GetError());
        return;
    }

    SDL_SetNumberProperty(properties, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    if (!MIX_PlayTrack(backgroundTrack, properties)) {
        SDL_Log("Music playback error: %s", SDL_GetError());
        SDL_DestroyProperties(properties);
        return;
    }

    SDL_DestroyProperties(properties);

    setUpTrack(hunterDieTrack, hunterDieAudio, "../audio/hunterDie.mp3");
    setUpTrack(hunterShootTrack, hunterShootAudio, "../audio/hunterShoot.mp3");
    setUpTrack(vampireAttackTrack, vampireAttackAudio, "../audio/vampireAttack.mp3");
    setUpTrack(vampireDieTrack, vampireDieAudio, "../audio/vampireDie.mp3");
    setUpTrack(winTrack, winAudio, "../audio/win.mp3");

    isPlayHunterDie = false;
    isPlayHunterShoot = false;
    isPlayVampireAttack = false;
    isPlayVampireDie = false;
    isPlayWin = false;
}

void AudioManager::setUpTrack(MIX_Track*& track, MIX_Audio*& audio, const char* audioPath) {
    track = MIX_CreateTrack(mixer);
    if (!track) {
        SDL_Log("Track creation error: %s", SDL_GetError());
        return;
    }

    audio = MIX_LoadAudio(mixer, audioPath, false);
    if (!audio) {
        SDL_Log("Music loading error: %s", SDL_GetError());
        return;
    }

    if (!MIX_SetTrackAudio(track, audio)) {
        SDL_Log("Can't add audio to track: %s", SDL_GetError());
        return;
    }
}

void AudioManager::play(MIX_Track* track) const {
    if (!MIX_PlayTrack(track, 0)) {
        SDL_Log("Music playback error: %s", SDL_GetError());
    }
}

void AudioManager::playHunterDie() {
    play(hunterDieTrack);
    isPlayHunterDie = true;
}

void AudioManager::playHunterShoot() {
    play(hunterShootTrack);
    isPlayHunterShoot = true;
}

void AudioManager::playVampireAttack() {
    play(vampireAttackTrack);
    isPlayVampireAttack = true;
}

void AudioManager::playVampireDie() {
    play(vampireDieTrack);
    isPlayVampireDie = true;
}

void AudioManager::playWin() {
    play(winTrack);
    isPlayWin = true;
}

bool AudioManager::getIsPlayHunterDie() const {
    return isPlayHunterDie;
}

bool AudioManager::getIsPlayHunterShoot() const {
    return isPlayHunterShoot;
}

bool AudioManager::getIsPlayVampireAttack() const {
    return isPlayVampireAttack;
}

bool AudioManager::getIsPlayVampireDie() const {
    return isPlayVampireDie;
}

bool AudioManager::getIsPlayWin() const {
    return isPlayWin;
}

void AudioManager::setIsPlayVampireAttackFalse() {
    isPlayVampireAttack = false;
}

void AudioManager::setIsPlayHunterShootFalse() {
    isPlayHunterShoot = false;
}