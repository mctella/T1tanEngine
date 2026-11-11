#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "AudioSystem.h"
#include <ios>
#include <string>
#include <string.h>
#include <fstream>

class ResourceManager
{
    public:
        ResourceManager();
        virtual ~ResourceManager();

        SongData readSongFromFile(const std::string& filepath);
        uint8_t** readSpriteMap(const std::string filepath, uint8_t &numPix);

        void freeSpriteMap(uint8_t **spriteMap, uint8_t numPix);
};

#endif // RESOURCEMANAGER_H
