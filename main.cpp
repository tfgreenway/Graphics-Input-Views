#define SDL_MAIN_HANDLED
#include "Engine.h"
#include "GameObject.h"
#include "SpriteComponent.h"
#include "BodyComponent.h"
#include "SlideComponent.h"
#include "ControllerComponent.h"
#include "BobComponent.h"
#include "ComponentFactory.h"
#include "AssetManager.h"

int main(int argc, char* argv[]) {
    // Initialize the engine
    if (!Engine::init("SDL2 Game Engine", 800, 600)) {
        return -1;
    }

    SDL_Renderer* renderer = Engine::getRenderer();  // Assuming Engine provides a getRenderer method
    ComponentFactory factory;
    factory.registerDefaults();

    // Load textures into the texture manager
    if (!AssetManager::loadAssets("assets.json", renderer)) {
        return -1;
    }

    auto gameObjects = factory.loadLevel("game.yaml");

    for (auto& gameObject : gameObjects) {
        BodyComponent* body = gameObject->get<BodyComponent>();
        if (!body) continue;

        gameObject->createPhysicsBody(
            Engine::getPhysics(),
            b2_dynamicBody,
            body->x(),
            body->y(),
            64,
            64,
            1.0f
        );

        if (gameObject->get<SlideComponent>()) {
            Engine::getPhysics().setGravityScale(
                gameObject->getPhysicsBody(), 0.0f
            );
        }

        Engine::addGameObject(std::move(gameObject));
    }

    // Run the engine, which will handle updating and drawing the game objects

    Physics& physics = Engine::getPhysics();

    b2Body* wall = physics.createBody(
        b2_staticBody,
        500,
        300
    );

    physics.addBoxFixture(wall, 40, 300, 0.0f);
    Engine::run();

    return 0;
}
