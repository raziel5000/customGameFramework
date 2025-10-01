# C++ Custom Game Framework

## Introduction

This project is a **custom 2D/3D game framework** built in **C++** on top of [**openFrameworks**](https://openframeworks.cc/).  
It provides a modular structure for handling **2D shapes, animations, collisions, input and task handling** in a real-time system,  
making it a base for experimental game development and interactive prototypes.

This is just a showcase for code reviewing. The full project size exceeds the file limits of Github.
You can find the full Visual Studio solution here on my [**Mega link**](https://mega.nz/file/oZwDDCCR#vEZGOQ0fqkHagv0nXLvo8e63FXwa9HCnELdROalt6ds).

The framework was designed with **modularity and extensibility** in mind, showcasing core concepts of **real-time code architecture**.

You can also download the bin folder and directly play the little prototype I developed as an example of working product. 

## Main Components

There are two main categories of classes:

### Engine Classes

These classes are meant to be as reusable as possible and implement core features needed on most games:

- **Task Schedule Manager**: This class acts as a simple cooperative scheduler.
Tasks are executed only when iterateAllTaskSchedules() or callTaskByID() is explicitly called from the main loop.
This schedule executes them only if their interval has elapsed.
- **Input Dispatcher & Manager**:
    - **Dispatcher**: InputDispatcher implements the **Observer** pattern and the *publisher* role. It allows multiple InputManager instances to subscribe to a given GameStateManager and receive input events (mouse move, mouse press, key press).
	-  **Manager**: InputManager implements the **Observer** *subscriber* role in the event system. It allows clients to register and remove callbacks for specific input events (mouse move, mouse press, key press). When an event occurs, the corresponding callback is invoked if present.
-  **Shape**: This class is a base graphical entity that can be drawn and animated. It stores position, velocity, rotation, colors, and dimensions.Animation and movement logic are delegated to an internal AnimationEntity (read below).
- **Animation Entity**: AnimationEntity manages the *animation state* of a **Shape**. It supports moving toward a coordinate at a fixed speed or duration, continuous free movement, and rotation toward coordinates or velocity. Typically, a Shape owns an AnimationEntity and delegates animation logic to it.
- **Collision Manager**:  This class is to test collision between two *vector-based* shapes. It's very accurate since it doesn't work with hitboxes but it checks for any intersection between shape outlines.
- **Raycast Evaluator**: RaycastEvaluator encapsulates *raycasting-based* 3D collision detection by internally applying the Müller-Trumbore intersection test. It provides methods to test intersections between moving shapes and mesh faces, calculate hit points and normals, and optionally compute rebound directions (reflection vectors).

### Specific Game Classes & Subclasses
- **Game State Manager**: GameStateManager is the central controller of the game flow. It manages the **main game loop**, game states (WAITING, RUNNING, GAMEOVER), entities (player, enemies, bullets, boundary, background), collision checks, sounds, and input (mouse, keyboard, serial/Arduino).
-  **Bullet Controller**: this class manages the lifecycle of bullets fired in the game.
It handles spawning bullets from entities, assigning them velocity and animations, updating their state, and removing those that go out of the playable screen boundaries.
- **Enemy Manager**: this class handles the creation, update, and rendering of enemy shapes (Foes).
It can spawn enemies at random positions along a circular boundary, orient them toward the center, animate their movement, and optionally auto-spawn new enemies at a configurable rate and speed.
- **Trippy Background**: TrippyBG is a silly name, I know. It's a visual effect manager that spawns and animates semi-transparent shapes.
  It randomly places circles on the screen, makes them grow over time, and removes them when they exceed a maximum size, producing a dynamic, psychedelic background.

These classes are meant to be as reusable as possible and implement core features needed on most games:

### Game State Management
- **`GameStateManager`**: Central orchestrator of the game loop.
  - Manages **WAITING**, **RUNNING**, and **GAMEOVER** states.
  - Coordinates player, enemies, bullets, collisions, and audio.
  - Sets up scheduled tasks and dispatches input events.
  - Handles gameplay logic such as scoring, combos, and life/boundary management.

## Key Features
- Modular **Entity Component system**.
- Cooperative **Task Scheduler** for timed tasks.
- Flexible **Input System** built upon the *Observer* pattern, supporting callbacks and external controllers.
- Simple but extendable **Collision Handling**.
- Basic State-Machine logic.

## Technology Stack
- **Language:** C++17
- **Multimedia Framework:** openFrameworks
- **Build:** Visual Studio (virtually cross-platform with openFrameworks)

##  Advanced C++ Techniques Used
- **Lambdas & STL algorithms** (`remove_if`, `any_of`) for clean event handling and data structures cleanup  
- **Smart pointers** (`shared_ptr`, `unique_ptr`) for safe memory management  
- **STL containers** (`vector`, `unordered_map`, `array`) to manage entities and events efficiently  
- **Observer pattern** via `InputManager` / `InputDispatcher` for event-driven design  
- **Custom scheduler** using lambdas for timed game tasks  

## Purpose
- A **learning and showcase project** for C++ real-time systems development.
- A **portfolio piece** demonstrating **OOP design patterns** (Observer, Dispatcher, Scheduler).
- A **foundation** for building more complex games or prototypes.

## 📄 License
Distributed under the **MIT License**.  
See `LICENSE` for more information.
