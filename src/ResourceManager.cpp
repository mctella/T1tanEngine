#include "ResourceManager.h"

ResourceManager::ResourceManager()
{
    //ctor
}

ResourceManager::~ResourceManager()
{
    //dtor
}

SongData ResourceManager::readSongFromFile(const std::string& filepath){
    std::ifstream file(filepath, std::ios::binary);
    if(!file.is_open()){
        throw std::runtime_error("Failed to open song file " + filepath);
    }

    SongData song;

    file.read(reinterpret_cast<char*>(&song.bpm), sizeof(float));

    uint8_t numSections = 0;
    file.read(reinterpret_cast<char*>(&numSections), sizeof(uint8_t));
    song.sections.resize(numSections);

    for(uint8_t s = 0; s < numSections; s++){
        uint8_t numTracks = 0;
        file.read(reinterpret_cast<char*>(&numTracks), sizeof(uint8_t));
        song.sections[s].tracks.resize(numTracks);

        for(uint8_t t = 0; t < numTracks; t++){
            TrackData& track = song.sections[s].tracks[t];

            file.read(reinterpret_cast<char*>(&track.volume), sizeof(float));

            uint32_t numNotes = 0;
            file.read(reinterpret_cast<char*>(&numNotes), sizeof(uint32_t));

            if(numNotes > 0){
                track.notes.resize(numNotes);
                file.read(reinterpret_cast<char*>(track.notes.data()), numNotes*sizeof(Note));
            }
        }
    }

    uint8_t numArrangments = 0;
    file.read(reinterpret_cast<char*>(&numArrangments), sizeof(uint8_t));
    if(numArrangments > 0){
        song.arrangement.resize(numArrangments);
        file.read(reinterpret_cast<char*>(song.arrangement.data()), numArrangments*sizeof(uint8_t));
    }

    return song;
}
