#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <memory>  // For std::unique_ptr
#include "Input.h"
#include "GameObject.h"
#include "View.h"
#include "ControllerComponent.h"
#include "Time.h"
#include "Physics.h"

class Engine {
public:
    static int width;
    static int height;
    static const int TARGET_FPS = 60;

    // Initialize the Engine (static)
    static bool init(const char* title, int width, int height) {
        Engine::width = width;
        Engine::height = height;
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
            return false;
        }

        window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
        if (!window) {
            SDL_Log("Failed to create window: %s", SDL_GetError());
            return false;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) {
            SDL_Log("Failed to create renderer: %s", SDL_GetError());
            return false;
        }

        isRunning = true;
        return true;
    }

    // Handle events (static)
    static void handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                isRunning = false;
            }

            if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (event.key.keysym.sym == SDLK_f) {
                    spawnRequested = true;
                }
                if (event.key.keysym.sym == SDLK_g) {
                    removeRequested = true;
                }
            }

            Input::processEvent(event);
        }
    }

    // Update all game objects (static)
    static void update() {

        if (spawnRequested) {
            spawnBox();
            spawnRequested = false;
        }

        if (removeRequested) {
            removeBox();
            removeRequested = false;
        }

        physics.update(static_cast<float>(Time::deltaTime));

        for (auto& gameObject : gameObjects) {
            b2Body* physicsBody = gameObject->getPhysicsBody();
        if (physicsBody) {
                b2Vec2 position = physicsBody->GetPosition();
                BodyComponent* body = gameObject->get<BodyComponent>();
                if (body) {
                    body->x() = Physics::toPixels(position.x);
                    body->y() = Physics::toPixels(position.y);
                }
            }
        }

        for (auto& gameObject : gameObjects) {
            gameObject->update();  // Update each GameObject
        }
        for (auto& gameObject : gameObjects) {
            if (gameObject->get<ControllerComponent>()) {
                BodyComponent* body = gameObject->get<BodyComponent>();
                if (body) {
                    view.setCenter(body->x(), body->y());
                }
                break;
            }
        }
    }


    // Render all game objects (static)
    static void render() {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        // Temporary visible physics wall
        SDL_Rect wallRect = {
            static_cast<int>(480 - view.x() + width / 2),
            static_cast<int>(150 - view.y() + height / 2),
            40,
            300
        };
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &wallRect);

        for (auto& gameObject : gameObjects) {
            gameObject->draw();
        }

        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);

        for (b2Body* body : spawnedBodies) {
            b2Vec2 position = body->GetPosition();

            SDL_Rect boxRect = {
                static_cast<int>(Physics::toPixels(position.x) - view.x() + width / 2 - 16),
                static_cast<int>(Physics::toPixels(position.y) - view.y() + height / 2 - 16),
                32,
                32
            };

            SDL_RenderFillRect(renderer, &boxRect);
        }

        SDL_RenderPresent(renderer);
    }


    // Clean up SDL resources (static)
    static void clean() {
        if (renderer) {
            SDL_DestroyRenderer(renderer);
        }
        if (window) {
            SDL_DestroyWindow(window);
        }
        SDL_Quit();
    }

    // Check if the engine is still running (static)
    static bool running() {
        return isRunning;
    }

    // Add a GameObject to the engine (static)
    static void addGameObject(std::unique_ptr<GameObject> gameObject) {
        gameObjects.push_back(std::move(gameObject));  // Add the game object to the list
    }

    //BOX SPAWNERRRR RAGHHH
    static void spawnBox() {
        auto object = std::make_unique<GameObject>();

        object->add<BodyComponent>(400, 100);

        object->createPhysicsBody(
            physics,
            b2_dynamicBody,
            400, 100,
            32, 32,
            1.0f
        );

        spawnedBodies.push_back(object->getPhysicsBody());
        spawnedObjects.push_back(std::move(object));
    }

    //This removes it bro

    static void removeBox() {
        if (spawnedBodies.empty()) {
            return;
        }

        physics.destroyBody(spawnedBodies.back());

        spawnedBodies.pop_back();
        spawnedObjects.pop_back();
    }

    // Run the engine (static)
    static void run() {
        Uint64 lastFrame = SDL_GetPerformanceCounter();
        const double targetFrameTime = 1000.0 / TARGET_FPS;
        while (isRunning) {
            Uint64 currentFrame = SDL_GetPerformanceCounter();
            Time::deltaTime = (currentFrame - lastFrame) / static_cast<double>(SDL_GetPerformanceFrequency());
            lastFrame = currentFrame;
            Uint64 frameStart = SDL_GetPerformanceCounter();

            handleEvents();
            update();
            render();
            Uint64 frameEnd = SDL_GetPerformanceCounter();
            double frameDuration = (frameEnd - frameStart) * 1000.0 /
            SDL_GetPerformanceFrequency();
            if (frameDuration < targetFrameTime) {
                SDL_Delay(static_cast<Uint32>(targetFrameTime - frameDuration));
            }
        }

        clean();
    }

    static SDL_Renderer* getRenderer() {
        return renderer;
    }

    static Physics& getPhysics() {
        return physics;
    }

    static View& getView() {
        return view;
    }

private:
    static bool isRunning;                               // Engine running state (static)
    static SDL_Window* window;                           // SDL window (static)
    static SDL_Renderer* renderer;                       // SDL renderer (static)
    static std::vector<std::unique_ptr<GameObject>> gameObjects;  // Track game objects
    static View view;
    static Physics physics;
    static bool spawnRequested;
    static bool removeRequested;
    static std::vector<std::unique_ptr<GameObject>> spawnedObjects;
    static std::vector<b2Body*> spawnedBodies;
};
