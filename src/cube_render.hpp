#pragma once
#include <array>
#include "raylib.h"
#include "rcamera.h"
#include "rlgl.h"

class CubeRenderer
{
private:
    Camera camera = { 0 };
    // Cube properties
    Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };
    float cubeSize = 5.0f;
    float cubeSize2 = 4.5f;
    // Rotation variables
    float rotationAngle = 0.0f;
    Vector3 rotationAxis = { 0.0f, 1.0f, 0.0f }; // Rotate around Y-axis

public:
    CubeRenderer()
    {
        camera.position = { 5.0f, 5.0f, 5.0f };
        camera.target = { 0.0f, 0.0f, 0.0f };
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;
    }

    void Draw()
    {
        rotationAngle += 1.0f;
        if (rotationAngle >= 360.0f) rotationAngle = 0.0f;

        ClearBackground(BLACK);
        BeginMode3D(camera);
        rlDisableDepthTest();

        // Draw the cube with rotation using transformation matrix
        rlPushMatrix();
        rlTranslatef(cubePosition.x, cubePosition.y, cubePosition.z);
        rlRotatef(rotationAngle, rotationAxis.x, rotationAxis.y, rotationAxis.z);

        // Draw the cube
        DrawCube({ 0,0,0 }, cubeSize, cubeSize, cubeSize, GRAY);
        DrawCube({ 0,0,0 }, cubeSize2, cubeSize2, cubeSize2, WHITE);
        //DrawCubeWires({0,0,0}, cubeSize, cubeSize, cubeSize, WHITE);

        rlPopMatrix();

        EndMode3D();
    }
};
