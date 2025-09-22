#pragma once
#include <array>
#include "raylib.h"
#include "rcamera.h"

class InfoBoxRenderer
{
private:
    Camera camera;
    int cameraMode;

public:
    InfoBoxRenderer(const Camera& cam, int mode) : camera(cam), cameraMode(mode)
    {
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
        // Controls info box
        DrawRectangle(5, 5, 330, 100, Fade(SKYBLUE, 0.5f));
        DrawRectangleLines(5, 5, 330, 100, BLUE);

        DrawText("Camera controls:", 15, 15, 10, BLACK);
        DrawText("- Move keys: W, A, S, D, Space, Left-Ctrl", 15, 30, 10, BLACK);
        DrawText("- Look around: arrow keys or mouse", 15, 45, 10, BLACK);
        DrawText("- Camera mode keys: 1, 2, 3, 4", 15, 60, 10, BLACK);
        DrawText("- Zoom keys: num-plus, num-minus or mouse scroll", 15, 75, 10, BLACK);
        DrawText("- Camera projection key: P", 15, 90, 10, BLACK);

        // Camera status box
        DrawRectangle(600, 5, 195, 100, Fade(SKYBLUE, 0.5f));
        DrawRectangleLines(600, 5, 195, 100, BLUE);

        DrawText("Camera status:", 610, 15, 10, BLACK);
        DrawText(TextFormat("- Mode: %s", GetCameraModeString()), 610, 30, 10, BLACK);
        DrawText(TextFormat("- Projection: %s", GetProjectionString()), 610, 45, 10, BLACK);
        DrawText(TextFormat("- Position: (%06.3f, %06.3f, %06.3f)", camera.position.x, camera.position.y, camera.position.z), 610, 60, 10, BLACK);
        DrawText(TextFormat("- Target: (%06.3f, %06.3f, %06.3f)", camera.target.x, camera.target.y, camera.target.z), 610, 75, 10, BLACK);
        DrawText(TextFormat("- Up: (%06.3f, %06.3f, %06.3f)", camera.up.x, camera.up.y, camera.up.z), 610, 90, 10, BLACK);
    }

private:
    const char* GetCameraModeString()
    {
        switch (cameraMode)
        {
        case CAMERA_FREE: return "FREE";
        case CAMERA_FIRST_PERSON: return "FIRST_PERSON";
        case CAMERA_THIRD_PERSON: return "THIRD_PERSON";
        case CAMERA_ORBITAL: return "ORBITAL";
        default: return "CUSTOM";
        }
    }

    const char* GetProjectionString()
    {
        switch (camera.projection)
        {
        case CAMERA_PERSPECTIVE: return "PERSPECTIVE";
        case CAMERA_ORTHOGRAPHIC: return "ORTHOGRAPHIC";
        default: return "CUSTOM";
        }
    }
};