#include "Engine.h"
#include <SDL2/SDL.h>
#include "Time.h"

// Definition of static members
bool Engine::isRunning = false;
SDL_Window* Engine::window = nullptr;
SDL_Renderer* Engine::renderer = nullptr;
std::vector<std::unique_ptr<GameObject>> Engine::gameObjects;
int Engine::width = 0;
View Engine::view;
int Engine::height = 0;
double Time::deltaTime = 0.0;
Physics Engine::physics;
bool Engine::spawnRequested = false;
bool Engine::removeRequested = false;
std::vector<std::unique_ptr<GameObject>> Engine::spawnedObjects;
std::vector<b2Body*> Engine::spawnedBodies;