#include "AudioSystem.h"

#include <iostream>
#include <fstream>

AudioSystem::AudioSystem()
{
    SDL_zero(spec);
    SDL_AudioSpec desired{};

    desired.freq = 44100;
    desired.format = AUDIO_S16SYS;
    desired.channels = 1;
    desired.samples = 1024;
    desired.callback = &AudioSystem::audioCallback;
    desired.userdata = this;

    device = SDL_OpenAudioDevice(nullptr, 0, &desired, &spec, 0);
    if(!device){
        throw InitError();
    }

    mixBuf.resize(spec.samples*spec.channels);
    sfxVoices.reserve(MAX_SFX_VOICES);
    SDL_PauseAudioDevice(device, 0);
}

AudioSystem::~AudioSystem()
{
    if(device){
        SDL_CloseAudioDevice(device);
    }
}

void AudioSystem::audioCallback(void* userdata, Uint8* stream, int len){
    auto* self = static_cast<AudioSystem*>(userdata);
    self->mix(reinterpret_cast<int16_t*>(stream), len / int(sizeof(int16_t)));
}

void AudioSystem::append(SoundBuffer& first, const SoundBuffer& other){
    first.samples.insert(first.samples.end(), other.samples.begin(), other.samples.end());
}

void AudioSystem::mix(int16_t* out, int n){
    if((size_t)n > mixBuf.size()) mixBuf.resize(n);
    std::fill(mixBuf.begin(), mixBuf.begin() + n, 0);

    auto addVoice = [&](Voice& v){
        const auto& s = v.buffer->samples;
        for(int i = 0; i < n; i++){
            if(v.pos >= s.size()){
                if(!v.loop) return;
                v.pos = 0;
            }
            mixBuf[i] += static_cast<int32_t>(s[v.pos++]*v.volume);
        }
    };

    if(music.buffer && !music.buffer->samples.empty() && !musicPaused){
        addVoice(music);
    }

    for(auto& v : sfxVoices) addVoice(v);

    sfxVoices.erase(
        std::remove_if(sfxVoices.begin(), sfxVoices.end(),
                       [](const Voice& v){ return v.pos >= v.buffer->samples.size(); }),
                    sfxVoices.end());

    /*if(sfxVoices.empty() && !pendingSfx.empty()){
        sfxVoices.push_back(pendingSfx.front());
        pendingSfx.pop();
    }*/

    for(int i = 0; i < n; i++){
        out[i] = static_cast<int16_t>(std::clamp(mixBuf[i], -32768, 32768));
    }
}

void AudioSystem::playMusic(const SoundBuffer& song, float volume){
    auto buf = std::make_shared<const SoundBuffer>(song);
    SDL_LockAudioDevice(device);
    music = Voice{buf, 0, volume, true};
    musicPaused = false;
    SDL_UnlockAudioDevice(device);
}

void AudioSystem::stopMusic(){
    SDL_LockAudioDevice(device);
    music.buffer.reset();
    SDL_UnlockAudioDevice(device);
}

void AudioSystem::pauseMusic(){
    SDL_LockAudioDevice(device);
    musicPaused = true;
    SDL_UnlockAudioDevice(device);
}

void AudioSystem::resumeMusic(){
    SDL_LockAudioDevice(device);
    musicPaused = false;
    SDL_UnlockAudioDevice(device);
}

void AudioSystem::playSfx(std::shared_ptr<const SoundBuffer> sound, float volume/*, bool queue*/){
    if(!sound || sound->samples.empty()) return;
    SDL_LockAudioDevice(device);
    if(sfxVoices.size() < MAX_SFX_VOICES){
        sfxVoices.push_back(Voice{std::move(sound), 0, volume, false});
    }/*else if(queue){
        pendingSfx.push(Voice{std::move(sound), 0, volume, false});
    }*/
    SDL_UnlockAudioDevice(device);
}

void AudioSystem::playSfx(const SoundBuffer& sound, float volume/*, bool queue*/){
    playSfx(std::make_shared<const SoundBuffer>(sound), volume/*, queue*/);
}

SoundBuffer AudioSystem::generateTone(float frequency, float duration, float volume){
    SoundBuffer sound;
    int sampleCount = static_cast<int>(spec.freq * duration);
    sound.samples.resize(static_cast<int>(sampleCount));

    float phase = 0.0f;
    float phaseStep = frequency / static_cast<float>(spec.freq);

    for(int i = 0; i < sampleCount; i++){
        float t = static_cast<float>(i) / static_cast<float>(sampleCount);
        float envelope = 1.0f - t;
        float wave = (phase < 0.5f) ? 1.0f : -1.0f;

        sound.samples[i] = static_cast<int16_t>(wave*envelope*volume*32767.0f);;
        phase += phaseStep;

        if(phase >= 1.0f)
            phase -= 1.0f;
    }

    return sound;
}

SoundBuffer AudioSystem::generateSong(std::vector<Note> melody, float bpm, float vol){
    SoundBuffer fullSong;
    float beatDur = 60.0f / bpm;

    for(const Note& note : melody){
        float dur = note.beats * beatDur;
        SoundBuffer tone;
        if(note.frequency > 0.0f){
            tone = generateTone(note.frequency, dur, vol);
        }else{
            tone.samples.resize(static_cast<size_t>(44100*dur), 0);
        }

        fullSong.samples.insert(
            fullSong.samples.end(),
            tone.samples.begin(),
            tone.samples.end()
        );
    }
    return fullSong;
}

void AudioSystem::playTone(float frequency, float duration, float volume){
    playSfx(generateTone(frequency, duration, 1.0f), volume);
}

SoundBuffer AudioSystem::mixTracks(const SoundBuffer& track1, const SoundBuffer& track2){
    SoundBuffer res;

    size_t maxSize = std::max(track1.samples.size(), track2.samples.size());
    res.samples.resize(maxSize, 0);

    for(size_t i = 0; i < maxSize; i++){
        int32_t samp1 = (i < track1.samples.size()) ? track1.samples[i] : 0;
        int32_t samp2 = (i < track2.samples.size()) ? track2.samples[i] : 0;

        res.samples[i] = static_cast<int16_t>(std::clamp(samp1+samp2, -32768, 32767));
    }
    return res;
}

SoundBuffer AudioSystem::buildFullTheme(const SongData& song){
    std::vector<SoundBuffer> compiledSections;

    for(const SectionData& section : song.sections){
        SoundBuffer mixedSections;
        bool isFirstTrack = true;

        for(const TrackData& track : section.tracks){
            SoundBuffer generatedTrack = generateSong(track.notes, song.bpm, track.volume);
            if(isFirstTrack){
                mixedSections = generatedTrack;
                isFirstTrack = false;
            }else{
                mixedSections = mixTracks(mixedSections, generatedTrack);
            }
        }
        compiledSections.push_back(mixedSections);
    }

    SoundBuffer fullSong;
    for(uint8_t sectionIndex : song.arrangement){
        const SoundBuffer& part = compiledSections[sectionIndex];

        fullSong.samples.insert(
            fullSong.samples.end(),
            part.samples.begin(),
            part.samples.end()
        );
    }

    return fullSong;
}
