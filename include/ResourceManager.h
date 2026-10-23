#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "AudioSystem.h"
#include <ios>
#include <string>
#include <fstream>

class ResourceManager
{
    public:
        ResourceManager();
        virtual ~ResourceManager();

        SongData readSongFromFile(const std::string& filepath);

};

#endif // RESOURCEMANAGER_H
