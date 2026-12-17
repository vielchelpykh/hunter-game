/**
 * @file AudioManager.hpp
 * @brief Contains the AudioManager class for managing game audio.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */

#pragma once


#include <SDL3_mixer/SDL_mixer.h>


/**
 * @class AudioManager
 * @brief Manages background music and sound effects in the game.
 *
 * Handles loading and playback of audio resources using SDL3_mixer.
 * Manages separate audio tracks for background music and game events,
 * including hunter actions, vampire actions, and winning the game.
 *
 * Also stores playback state flags to prevent certain sound effects
 * from being played repeatedly.
 */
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

    /**
     * @brief Creates an audio track and loads an audio file into it.
     *
     * Creates a new track, loads the audio file from the specified path,
     * and assigns the loaded audio to the track.
     * Logs an error if any operation fails.
     *
     * @param track Reference to the pointer where the created track is stored.
     * @param audio Reference to the pointer where the loaded audio is stored.
     * @param audioPath Path to the audio file.
     */
    void setUpTrack(MIX_Track*& track, MIX_Audio*& audio, const char* audioPath);

    /**
     * @brief Plays the specified audio track once.
     *
     * @param track Pointer to the audio track to play.
     */
    void play(MIX_Track* track) const;

    bool isPlayHunterDie;
    bool isPlayHunterShoot;
    bool isPlayVampireAttack;
    bool isPlayVampireDie;
    bool isPlayWin;
public:
    /**
     * @brief Initializes the audio manager and loads game audio resources.
     *
     * Creates audio tracks, loads background music and sound effects,
     * and starts background music in an infinite loop.
     * Initializes all sound playback flags to false.
     *
     * @param mixer Pointer to the SDL mixer used for audio playback.
     */
    AudioManager(MIX_Mixer* mixer);

    /**
     * @brief Plays the hunter death sound effect.
     *
     * Sets the corresponding playback flag to true.
     */
    void playHunterDie();

    /**
     * @brief Plays the hunter shooting sound effect.
     *
     * Sets the corresponding playback flag to true.
     */
    void playHunterShoot();

    /**
     * @brief Plays the vampire attack sound effect.
     *
     * Sets the corresponding playback flag to true.
     */
    void playVampireAttack();

    /**
     * @brief Plays the vampire death sound effect.
     *
     * Sets the corresponding playback flag to true.
     */
    void playVampireDie();

    /**
     * @brief Plays the victory sound effect.
     *
     * Sets the corresponding playback flag to true.
     */
    void playWin();

    /**
     * @brief Checks whether the hunter death sound has been played.
     *
     * @return true if the sound has been played, false otherwise.
     */
    bool getIsPlayHunterDie() const;

    /**
     * @brief Checks whether the hunter shooting sound has been played.
     *
     * @return true if the sound has been played, false otherwise.
     */
    bool getIsPlayHunterShoot() const;

    /**
     * @brief Checks whether the vampire attack sound has been played.
     *
     * @return true if the sound has been played, false otherwise.
     */
    bool getIsPlayVampireAttack() const;

    /**
     * @brief Checks whether the vampire death sound has been played.
     *
     * @return true if the sound has been played, false otherwise.
     */
    bool getIsPlayVampireDie() const;

    /**
     * @brief Checks whether the victory sound has been played.
     *
     * @return true if the sound has been played, false otherwise.
     */
    bool getIsPlayWin() const;

    /**
     * @brief Resets the vampire attack sound playback flag.
     *
     * Allows the vampire attack sound to be played again.
     */
    void setIsPlayVampireAttackFalse();

    /**
     * @brief Resets the hunter shooting sound playback flag.
     *
     * Allows the hunter shooting sound to be played again.
     */
    void setIsPlayHunterShootFalse();
};