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
        //throw std::runtime_error("Failed to open song file " + filepath);
        return SongData();
    }

    char sign[4];
    file.read(sign, 4);
    if(strncmp(sign, "T1RK", 4)) return SongData();

    SongData song;
    //1) bpm - float
    file.read(reinterpret_cast<char*>(&song.bpm), sizeof(float));
    //2) num sections - uint8
    uint8_t numSections = 0;
    file.read(reinterpret_cast<char*>(&numSections), sizeof(uint8_t));
    song.sections.resize(numSections);
    // for each numsection
    for(uint8_t s = 0; s < numSections; s++){
        //3) num tracks - uint8
        uint8_t numTracks = 0;
        file.read(reinterpret_cast<char*>(&numTracks), sizeof(uint8_t));
        song.sections[s].tracks.resize(numTracks);
        // for each num track
        for(uint8_t t = 0; t < numTracks; t++){
            TrackData& track = song.sections[s].tracks[t];
            // 4) volume - float
            file.read(reinterpret_cast<char*>(&track.volume), sizeof(float));
            // 5) num notes
            uint32_t numNotes = 0;
            file.read(reinterpret_cast<char*>(&numNotes), sizeof(uint32_t));
            // for each note
            if(numNotes > 0){
                // 6) freq & beat
                track.notes.resize(numNotes);
                file.read(reinterpret_cast<char*>(track.notes.data()), numNotes*sizeof(Note));
            }
        }
    }

    // 7) num arr
    uint8_t numArrangments = 0;
    file.read(reinterpret_cast<char*>(&numArrangments), sizeof(uint8_t));
    // for each arr
    if(numArrangments > 0){
        // 8) arr
        song.arrangement.resize(numArrangments);
        file.read(reinterpret_cast<char*>(song.arrangement.data()), numArrangments*sizeof(uint8_t));
    }

    return song;
}

uint8_t** ResourceManager::readSpriteMap(const std::string filepath, uint8_t &numPix){
    std::ifstream file(filepath, std::ios::binary);
    if(!file.is_open()){
        //throw std::runtime_error("Failed to open song file " + filepath);
        return nullptr;
    }

    char sign[4];
    file.read(sign, 4);
    if(strncmp(sign, "TSM8", 4)) return nullptr;

    file.read(reinterpret_cast<char*>(&numPix), sizeof(uint8_t));

    uint8_t **arr = new uint8_t*[numPix*2];
    for(uint8_t i = 0; i < (numPix*2); i++){
        arr[i] = new uint8_t[numPix];
        for(uint8_t j = 0; j < numPix; j++){
            file.read(reinterpret_cast<char*>(&arr[i][j]), sizeof(uint8_t));
        }
    }

    return arr;
}

void ResourceManager::freeSpriteMap(uint8_t **spriteMap, uint8_t numPix){
    for(uint8_t i = 0; i < numPix; i++){
        free(spriteMap[i]);
    }
}
