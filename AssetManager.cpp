#include "AssetManager.h"
#include "Textures.h"
#include <nlohmann/json.hpp>
#include <fstream>

bool AssetManager::loadAssets(const std::string& jsonPath, SDL_Renderer* renderer) {
    std::ifstream file(jsonPath);

    if (!file) {
        SDL_Log("Failed to open asset file: %s", jsonPath.c_str());
        return false;
    }

    nlohmann::json data;
    file >> data;

    auto assets = data["assets"];

    for (auto& asset : assets.items()) {
        if (!Textures::load(asset.key(), asset.value(), renderer)) {
            return false;
        }
    }
    return true;
}