# T1tanEngine - 2D C++ Game Engine & Custom Asset Pipeline

A 2D game engine written in C++ using SDL2, paired with a custom editor for proprietary image and song formats used across playable games (**Pong**, **Tetris**, and **Pac-Man** in progress).

## Highlights for Reviewers
- **Custom Asset Formats & Editor:** Author and edit custom image and song formats instead of relying on standard media files, loaded directly by the engine.
- **Multi-Game Validation:** Engine features are tested across distinct gameplay loops rather than a single hardcoded demo.
- **Modular Structure:** Separation between core engine systems, custom format tooling, and individual games.

## Custom Image, Song & Tilemap Formats
- **T1tan Record Keys - T1RK (.trk) :** contains BPM, number of sections, for each section number of tracks, for each track volume, number of notes, and for each note frequency (in Hz) and duration (in beats).
        After every section is over, number of tracks and track arrangement. This allows the engine to create a single Audio stream which can be made of multiple tracks, can loop without redundancy and can change speed easily.
- **T1tan Sprite Map - TSM8 (.tsm) :** contains the number of pixel each row contains, then twice as many rows each long that number. Each byte is a pixel: the first half contains the palette color index,
        the second contains the shader multiplier. This allows the engine to create different textures with different palettes from the same file, and to have different shades with smaller palettes.
- **T1tan Tile Map - T1TM (.ttm):** contains the number of rows, then each row begins with number of columns of that row, which then contains a quantity and a tileset index.
        The engine, after pairing it with a Tileset texture, can create a texture from the file by repeating as much as the quantity indicates the tileset index indicated right after.

## Current Status & Next Steps
- **Pong:** First test project. Playable.
- **Tetris:** Fully Playable with music and sound effects. Supports Game Controller.
- **TextEdit:** Tool for custom assets. Working. Can save and open file with windows dialog, can scroll horizontally and vertically.
- **Pac-Man (WIP):** Implemented Tileset and Tilemap for the maze. Implementing Entity and Animations. 


# T1tanEngine - Motore di Gioco 2D in C++ & Gestione Risorse Personalizzata

Un Motore di Gioco scritto in C++ usando SDL2, insieme ad un editor di formati di audio e immagine proprietari, usato attraverso vari giochi funzionanti (**Pong**, **Tetris**, **PacMan** ancora in sviluppo).

## Highlights 
