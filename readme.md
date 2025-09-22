# Mask Demo - 3D Camera with Rendering Effects

![Raylib Mask Demo](./view.jpg)
A raylib demo that show different rendering modes using masks, multiple cameras, and shader effects.

## Features

- **Multiple Camera Modes**: First-person, third-person, free, and orbital camera views
- **Rendering Modes**: Four different visualization modes including masked rendering
- **Real-time Switching**: Change between perspective and orthographic projection
- **Shader Effects**: Custom mask shader for advanced rendering techniques
- **Interactive 3D Environment**: Navigate through a 3D scene with cube objects

## Controls

- **1**: Switch to Free Camera mode
- **2**: Switch to First Person Camera mode
- **3**: Switch to Third Person Camera mode
- **4**: Switch to Orbital Camera mode
- **P**: Toggle between Perspective and Orthographic projection
- **M**: Cycle through different mask modes (0-3)
- **Mouse**: Look around (in appropriate camera modes)
- **WASD**: Move around the scene

## Mask Modes

1. **Mode 0**: Background with masked scene (default)
2. **Mode 1**: Background only
3. **Mode 2**: Scene only
4. **Mode 3**: Mask only

## Building the Application

### Prerequisites

- C++ compiler (GCC, Clang, or MSVC) supporting C++17
- CMake (version 3.5 or higher)
- Zlib library (included as zlib-ng in the project)

### Build Instructions

The project uses CMake for building and includes raylib and zlib-ng as subdirectories:

1. Clone or download the source code
2. Navigate to the project directory
3. Copy libraries:
- raylib to libs\raylib
- zlib to libs\zlib-ng-2.2.4

4. Create build directory and compile:

```bash
mkdir build
cd build
cmake ..
make
```

The project will automatically build the required dependencies (raylib and zlib-ng) as part of the build process.

## Project Structure

The application consists of several components:

- `MaskDemoMain`: Main application class that coordinates all components
- `BackgroundRenderer`: Handles background rendering
- `SceneRenderer`: Manages 3D scene rendering
- `InfoBoxRenderer`: Displays information and UI elements
- `CubeRenderer`: Renders cube objects in the scene
- `MaskShader`: Handles custom shader effects for masking

## Dependencies

- [raylib](https://www.raylib.com/) - Simple and easy-to-use library to learn videogames programming (included as subdirectory)
- [zlib-ng](https://github.com/zlib-ng/zlib-ng) - zlib data compression library for next-generation systems (included as subdirectory)