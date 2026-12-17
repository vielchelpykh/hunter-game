#pragma once


#include <SDL3_mixer/SDL_mixer.h>

class AudioManager {
private:
    MIX_Mixer* mixer;

    MIX_Track* backgroundTrack;
    MIX_Audio* backgorundAudio;

    MIX_Track* hunterDieTrack;
    MIX_Audio* hunterDieAudio;

    MIX_Track* hunterShootTrack;
    MIX_Audio* hunterShootAudio;

    MIX_Track* vampireAttackTrack;
    MIX_Audio* vampireAttackAudio;

    MIX_Track* vampireDieTrack;
    MIX_Audio* vampireDieAudio;

    MIX_Track* winTrack;
    MIX_Audio* winAudio;

    void setUpTrack(MIX_Track*& track, MIX_Audio*& audio, const char* audioPath);
    void play(MIX_Track* track) const;

    bool isPlayHunterDie;
    bool isPlayHunterShoot;
    bool isPlayVampireAttack;
    bool isPlayVampireDie;
    bool isPlayWin;
public:
    AudioManager(MIX_Mixer* mixer);

    void playHunterDie();
    void playHunterShoot();
    void playVampireAttack();
    void playVampireDie();
    void playWin();

    bool getIsPlayHunterDie() const;
    bool getIsPlayHunterShoot() const;
    bool getIsPlayVampireAttack() const;
    bool getIsPlayVampireDie() const;
    bool getIsPlayWin() const;

    void setIsPlayVampireAttackFalse();
    void setIsPlayHunterShootFalse();
};