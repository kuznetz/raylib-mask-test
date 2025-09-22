#pragma once
#include <array>
#include "raylib.h"
#include "rcamera.h"

constexpr int MAX_COLUMNS = 20;

class SceneRenderer
{
private:
    Camera camera;
    int cameraMode;
    std::array<float, MAX_COLUMNS> heights;
    std::array<Vector3, MAX_COLUMNS> positions;
    std::array<Color, MAX_COLUMNS> colors;

public:
    SceneRenderer(const Camera& cam, int mode)
        : camera(cam), cameraMode(mode)
    {
        GenerateColumns();
    }

    void GenerateColumns()
    {
        for (int i = 0; i < MAX_COLUMNS; i++)
        {
            heights[i] = static_cast<float>(GetRandomValue(1, 12));
            positions[i] = Vector3{
                static_cast<float>(GetRandomValue(-15, 15)),
                heights[i] / 2.0f,
                static_cast<float>(GetRandomValue(-15, 15))
            };
            colors[i] = Color{
                static_cast<unsigned char>(GetRandomValue(20, 255)),
                static_cast<unsigned char>(GetRandomValue(10, 55)),
                30, 255
            };
        }
    }

    void SetCamera(const Camera& cam)
    {
        camera = cam;
    }

    void SetCameraMode(int mode)
    {
        cameraMode = mode;
    }

    void Draw()
    {
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        DrawPlane(Vector3{ 0.0f, 0.0f, 0.0f }, Vector2{ 32.0f, 32.0f }, LIGHTGRAY);
        DrawCube(Vector3{ -16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, BLUE);
        DrawCube(Vector3{ 16.0f, 2.5f, 0.0f }, 1.0f, 5.0f, 32.0f, LIME);
        DrawCube(Vector3{ 0.0f, 2.5f, 16.0f }, 32.0f, 5.0f, 1.0f, GOLD);

        for (int i = 0; i < MAX_COLUMNS; i++)
        {
            DrawCube(positions[i], 2.0f, heights[i], 2.0f, colors[i]);
            DrawCubeWires(positions[i], 2.0f, heights[i], 2.0f, MAROON);
        }

        if (cameraMode == CAMERA_THIRD_PERSON)
        {
            DrawCube(camera.target, 0.5f, 0.5f, 0.5f, PURPLE);
            DrawCubeWires(camera.target, 0.5f, 0.5f, 0.5f, DARKPURPLE);
        }

        EndMode3D();
    }
};
