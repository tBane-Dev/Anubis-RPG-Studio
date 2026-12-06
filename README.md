# Anubis-RPG-Studio v0.03

## Contents
- [Description](#description)
- [Screenshots](#screenshots)
- [Installation](#installation)
- [Technology](#technology)
- [License](#license)
- [ModelsEditor](#models_editor)

## Description
**Anubis-RPG-Studio** is tool to create games RPG 3D.

## Screenshots
![Screenshot](screenshots/01.png)
![Screenshot](screenshots/02.png)
![Screenshot](screenshots/03.png)
![Screenshot](screenshots/04.png)
![Screenshot](screenshots/05.png)
![Screenshot](screenshots/06.png)
![Screenshot](screenshots/07.png)
![Screenshot](screenshots/08.png)
![Screenshot](screenshots/09.png)
![Screenshot](screenshots/10.png)
![Screenshot](screenshots/11.png)
![Screenshot](screenshots/12.png)
![Screenshot](screenshots/13.png)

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

11. Set the Working Directory 
`Project -> Properties -> Debugging -> Working Directory -> "$(ProjectDir)/../Anubis-RPG-Studio"`

12. Exe is in **build/Debug** lub **build/Release**

## Techonology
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

## Models Editor
Models Editor is a tool in Anubis RPG Studio for loading and checking 3D models (GLB) before you use them on the map.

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