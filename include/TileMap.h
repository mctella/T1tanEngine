#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>

#include "Renderer.h"
#include "Camera.h"
#include "Tile.h"

class TileMap
{
    public:
        TileMap();
        virtual ~TileMap();

        void load();
        void render(Renderer& renderer, const Camera& camera);

        Tile getTile(int x, int y) const;

    protected:

    private:
        std::vector<std::vector<Tile>> tiles;
};

#endif // TILEMAP_H
