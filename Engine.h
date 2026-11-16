#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <memory>  // For std::unique_ptr
#include "Input.h"
#include "GameObject.h"
#include "View.h"
#include "ControllerComponent.h"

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
            Input::processEvent(event);  // Call static Input method
        }
    }

    // Update all game objects (static)
    static void update() {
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

        for (auto& gameObject : gameObjects) {
            gameObject->draw();  // Draw each GameObject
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

    static View& getView() {
        return view;
    }

private:
    static bool isRunning;                               // Engine running state (static)
    static SDL_Window* window;                           // SDL window (static)
    static SDL_Renderer* renderer;                       // SDL renderer (static)
    static std::vector<std::unique_ptr<GameObject>> gameObjects;  // Track game objects
    static View view;
};
