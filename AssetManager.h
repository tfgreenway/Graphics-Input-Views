#pragma once

#include <string>
#include <SDL2/SDL.h>

class AssetManager {
public:
    static bool loadAssets(const std::string& jsonPath, SDL_Renderer* renderer);
};