#pragma once
#include "Component.h"
#include "BodyComponent.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <memory>
#include "Textures.h"
#include "Engine.h"

class SpriteComponent : public Component {
public:
    SpriteComponent(GameObject& parent, std::string textureKey )
        : Component(parent), texture(nullptr) {
        texture = Textures::get(textureKey);
        if (!texture) {
            SDL_Log("Failed to load texture for key: %s", textureKey.c_str());
        }
    }
    void update() override {}

    void draw() override {
        auto body = parent().get<BodyComponent>();

        if (body) {
            View& view = Engine::getView();

            SDL_Rect dst = {
                static_cast<int>(body->x() - view.x() + Engine::width / 2),
                static_cast<int>(body->y() - view.y() + Engine::height / 2),
                64,
                64
            };

            double angleDegrees = 0.0;
            b2Body* physicsBody = parent().getPhysicsBody();

            if (physicsBody) {
                angleDegrees = physicsBody->GetAngle() * (180.0 / 3.14159265);
            }

            SDL_Point center = { 32, 32 };

            SDL_RenderCopyEx(
                Engine::getRenderer(),
                texture,
                nullptr,
                &dst,
                angleDegrees,
                &center,
                SDL_FLIP_NONE
            );
        }
    }



private:
    SDL_Texture* texture;
};