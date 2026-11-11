#ifndef AUDIOSYSTEM_H
#define AUDIOSYSTEM_H

#include "SDL2/SDL.h"
#include "InitError.h"
#include <cstdint>
#include <vector>
#include <utility>
#include <memory>
#include <queue>
#include <algorithm>

namespace NoteCodes {
    inline constexpr float C4 = 261.63f;
    inline constexpr float C4S = 277.18f;
    inline constexpr float D4 = 293.66f;
    inline constexpr float D4S = 311.13f;
    inline constexpr float E4 = 329.63f;
    inline constexpr float F4 = 349.23f;
    inline constexpr float F4S = 369.99f;
    inline constexpr float G4 = 392.00f;
    inline constexpr float G4S = 415.30f;
    inline constexpr float A4 = 440.00f;
    inline constexpr float A4S = 466.16f;
    inline constexpr float B4 = 493.88f;
};

struct Note{
    float frequency;
    float beats;
};

struct TrackData{
    float volume;
    std::vector<Note> notes;
};

struct SectionData{
    std::vector<TrackData> tracks;
};

struct SongData{
    float bpm;
    std::vector<SectionData> sections;
    std::vector<uint8_t> arrangement;
};

struct SoundBuffer{
    std::vector<int16_t> samples;
};

class AudioSystem
{
    public:
        AudioSystem();
        ~AudioSystem();

        SoundBuffer generateTone(float frequency, float duration, float volume);
        SoundBuffer generateSong(std::vector<Note> melody, float bpm, float vol);
        SoundBuffer mixTracks(const SoundBuffer& track1, const SoundBuffer& track2);

        void append(SoundBuffer& first, const SoundBuffer& other);

        void playMusic(const SoundBuffer& song, float volume = 0.5f);
        void stopMusic();
        void playSfx(std::shared_ptr<const SoundBuffer> sound, float volume = 1.0f/*, bool queue = false*/);
        void playSfx(const SoundBuffer& sound, float volume = 1.0f/*, bool queue = false*/);
        void playTone(float frequency, float duration, float volume = 0.25f);
        SoundBuffer buildFullTheme(const SongData& song);

        void pauseMusic();
        void resumeMusic();
    private:
        struct Voice {
            std::shared_ptr<const SoundBuffer> buffer;
            size_t pos = 0;
            float volume = 1.0f;
            bool loop = false;
        };

        static void audioCallback(void* userdata, Uint8* stream, int len);
        void mix(int16_t* out, int sampleCount);

        SDL_AudioDeviceID device = 0;
        SDL_AudioSpec spec{};

        Voice music;
        std::vector<Voice> sfxVoices;
        std::vector<int32_t> mixBuf;
        //std::queue<Voice> pendingSfx;
        static constexpr size_t MAX_SFX_VOICES = 16;

        bool musicPaused = false;
};

#endif // AUDIOSYSTEM_H
