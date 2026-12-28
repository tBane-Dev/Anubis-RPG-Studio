# Anubis-RPG-Studio v0.082

![Screenshot](screenshots/0_baner.png)
![Screenshot](screenshots/0_preview.png)

## Contents
- [Description](#description)
- [Installation](#installation)
- [Technology](#technology)
- [License](#license)
- [Map Editor](#map-editor)
- [Models Editor](#models-editor)
- [Prefabs Editor](#prefabs-editor)
- [Buildings Editor](#buildings-editor)
- [Quests Editor](#quests-editor)

## Description
**Anubis-RPG-Studio** is tool to create games RPG 3D.

## Installation
1. Download and install Visual Studio 2022
2. Download and install CMake
3. Download Library SFML-3.1.0 (https://www.sfml-dev.org/) and place it in `C:\SFML-3.1.0`.
4. Open The **Command Prompt (cmd)**.
5. Go to project directory:
`
cd ..\..\Anubis-RPG-Studio
`
6. Create directory **build**:
`
mkdir build
`
7. Go to directory **build**:
`
cd build
`
8. Create project using **CMake**:
`
cmake ..
`
9. Build project:
`
cmake --build .
`

10. Set the Working Directory 
`Project -> Properties -> Debugging -> Working Directory -> "$(ProjectDir)/../Anubis-RPG-Studio"`

11. Exe is in **build/Debug** or **build/Release**

## Technology
Program created in C++ with using SFML 3.1.0 and OpenGL 4.6.0.
  
## License
Open License – Attribution

This program may be:
- Downloaded
- Copied
- Modified
- Used in personal and commercial projects

Provided that:
- Attribution to the original author is retained
- The source (link to the repository) is provided
- In the event of modification, it must be clearly stated that the program was modified and by whom.

## Map Editor
Map Editor is the main tool in Anubis RPG Studio. Here you build the game world: the terrain, the water and all the objects on the map.

![Screenshot](screenshots/1_map_editor_01.png)
![Screenshot](screenshots/1_map_editor_02.png)
![Screenshot](screenshots/1_map_editor_03.png)
![Screenshot](screenshots/1_map_editor_04.png)
![Screenshot](screenshots/1_map_editor_05.png)

- Big map in chunks – the map is split into chunks, so you can work on a very large world. New chunks can be added on every side of the map.
- Smooth 3D terrain – the terrain is not made of tiles. You paint it with a brush, and ground types blend smoothly into each other (texture splatting).
- 8 ground types – water, beach, meadow, swamp, bog, highland, dry lava and lava.
- Terrain height tools – raise, lower, smooth, flatten and slope, with a circle or square brush and a changeable brush size.
- Water – water is a separate object with its own shader (ocean, swamp and lava). Fill an area with one click, fix the shape with a brush or eraser, and change the water level by dragging with the left mouse button.
- Palette – choose terrain, water and objects from categories (Nature, Monsters and more). Every object has a 3D preview.
- Placing objects – put prefabs on the map, select them with a click and rotate them with the right mouse button.
- Shadows and wind – objects cast shadows from the sun, and plants move in the wind.
- Sounds – ambient sounds, like the ocean, play when the camera is close.
- Camera – move with WASD or the arrow keys, pan with the middle mouse button and zoom with the mouse wheel.
- Render options – show extra information on the map, like chunk info, colliders and paths.
- Save and load – the whole map is saved in one .anubis file, together with the 3D models it uses.
- Other editors – open the Models Editor, Prefabs Editor and Buildings Editor from the Tools menu.

## Models Editor
Models Editor is a tool in Anubis RPG Studio for loading and checking 3D models (GLB) before you use them on the map.

![Screenshot](screenshots/2_models_editor_01.png)
![Screenshot](screenshots/2_models_editor_02.png)
![Screenshot](screenshots/2_models_editor_03.png)

- Load and preview models – models are loaded with a custom GLB parser and shown in a 3D preview with their animations.
- Model statistics – see basic information about the model, like meshes and animations.
- Skeleton view – show the bones of the model on top of the mesh (Render → Skeleton).
- Colliders – add sphere colliders to a model. Each sphere can have a different radius on every axis (X, Y, Z), so it can fit the shape of the model better.
- Place a new collider with a mouse click, Enter or Space.
- Select a collider and drag it with the mouse.
- Move the selected collider with W/S or Up/Down (up and down), A/D or Left/Right(left and right) and Q/E or PageUp/PageDown (forward and back). The directions follow the camera.
- Delete removes the selected collider
- 0 or Num0 resets selected collider position.
- Collider display modes – None, Wireframe or Solid (Render → Colliders). The collider under the cursor is highlighted.
- Camera views – keys 1–4 show the model from the front, left, back and right.

## Prefabs Editor
In Progress

![Screenshot](screenshots/3_prefabs_editor_01.png)

## Buildings Editor
In Progress

![Screenshot](screenshots/4_buildings_editor_01.png)

## Quests Editor
In Progress

![Screenshot](screenshots/5_quests_editor_01.png)