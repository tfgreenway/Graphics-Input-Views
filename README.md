# Component Example

A C++ game engine project built with SDL2. The project uses a component-based architecture, allowing game objects to combine different behaviors such as sprites, movement, and player controls.

Game objects and their components can be defined in a YAML configuration file and created at runtime using a `ComponentFactory`.

## Components

The game uses a component-based architecture. Each `GameObject` can contain multiple components that provide different behaviors.

The project includes the following components:

- **SpriteComponent:** Displays a texture for a game object.
- **BodyComponent:** Stores position and movement information for a game object.
- **ControllerComponent:** Handles player input using the keyboard.
- **SlideComponent:** Moves an object horizontally between specified boundaries.
- **BobComponent:** Moves an object vertically to create a bobbing effect.

## YAML Loading

The `ComponentFactory` creates components based on their types and settings in `game.yaml`. This allows game objects and their components to be configured in a YAML file instead of being created manually in `main.cpp`.

## JSON Asset Management [IMPROVEMENT]

Asset manager will load images from the resource files via a JSON configuration file in a new and efficient way so it makes it easier of accessing the assets. 
It gives us the ability to use keywords for finding the textures instead of just loading each image everywhere, giving the textures loaded to those set names we give the characters, and the assets.json file lets us give each image file attached to a name.

## View and Camera System [IMPROVEMENT]

The view class will help us keep the screen focused on the player while we build the world around it, allowing it to be a simple camera that helps follow the player around and make sure to put the player in the middle of the frame.
It uses position from the 'hero' to make the screen focus in the square it is in, rather than a fixated area.
It also draws the sprites based on the position of the camera, making the world seem to move around and make the player move, even though the player is staying in the middle of the screen.

## Frame Rate Limiting and Delta Time [IMPROVEMENT]

We added a 60 FPS target to try to stay consistent of drawing the game, making it so it doesn't do it too much and not use unecessary processing power, but also lets it update at a rate that is smooth.
We do this by multiplying the speed by the delta time to keep it consistent as the 60 FPS might fluctuate and so that way it doesn't seme to "slow down".

## Requirements

- C++ compiler compatible with the project
- Visual Studio with C++ development tools
- SDL2
- yaml-cpp

## Building and Running

1. Clone or download the repository.
2. Open `Component Example.sln` in Visual Studio.
3. Allow Visual Studio to finish loading the project and dependencies.
4. Build the solution.
5. Run the project using the Local Windows Debugger.

## Configuration

Game objects and their components are defined in `game.yaml`. The `ComponentFactory` reads this configuration and creates the corresponding components when the game starts.

## Demo Controls and Verification

Use WASD to move! The camera follows you, which you can see as you move in a direction the enemy will seem to move away from you.
Your camera is a box around you! You are always at the center of the camera, so whenever you move, stuff around you should move as well, such as moving away from the enemy!
The enemy just moves back and fourth up and down, and you should see two squirrels, one being you the one you control, and one that is the enemy, the one moving back and fourth.

## Game Demo

The screenshot below shows the game running with the player and enemy objects. I can move the player around and seem to move anywhere while the enemy stays in a single area moving independently.

![Game demo screenshot](images/game-demo-improved.png)