#include "raylib.h"
#include "rcamera.h"
#include <array>
#include "background_render.hpp"
#include "scene_render.hpp"
#include "infobox_render.hpp"
#include "cube_render.hpp"
#include "shader.hpp"

class MaskDemoMain
{
private:
    const int screenWidth = 1920;
    const int screenHeight = 1080;
    float time = 0.0f;

    RenderTexture2D backgroundTex;
    RenderTexture2D maskTex;
    RenderTexture2D sceneTex;

    Camera camera;
    int cameraMode;
    int maskMode = 0;

    // Renderers
    BackgroundRenderer backgroundRenderer;
    SceneRenderer sceneRenderer;
    InfoBoxRenderer infoBoxRenderer;
    CubeRenderer cubeRenderer;
    MaskShader maskShader;

public:
    MaskDemoMain()
        : cameraMode(CAMERA_FIRST_PERSON),
        backgroundRenderer(screenWidth, screenHeight),
        sceneRenderer(camera, cameraMode),
        infoBoxRenderer(camera, cameraMode)
    {
        SwitchToPerspective();

        // Update renderers with initial camera
        sceneRenderer.SetCamera(camera);
        infoBoxRenderer.SetCamera(camera);
    }

    void Initialize()
    {
        InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera first person");
        backgroundTex = LoadRenderTexture(screenWidth, screenHeight);
        maskTex = LoadRenderTexture(screenWidth, screenHeight);
        sceneTex = LoadRenderTexture(screenWidth, screenHeight);
        maskShader.init();

        BeginTextureMode(backgroundTex);
        backgroundRenderer.Draw();
        EndTextureMode();

        maskShader.setResolution(screenWidth, screenHeight);

        DisableCursor();
        SetTargetFPS(60);
    }

    void HandleInput()
    {
        if (IsKeyPressed(KEY_ONE))
        {
            cameraMode = CAMERA_FREE;
            camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        }

        if (IsKeyPressed(KEY_TWO))
        {
            cameraMode = CAMERA_FIRST_PERSON;
            camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        }

        if (IsKeyPressed(KEY_THREE))
        {
            cameraMode = CAMERA_THIRD_PERSON;
            camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        }

        if (IsKeyPressed(KEY_FOUR))
        {
            cameraMode = CAMERA_ORBITAL;
            camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        }
        if (IsKeyPressed(KEY_P))
        {
            if (camera.projection == CAMERA_PERSPECTIVE)
            {
                SwitchToOrthographic();
            }
            else if (camera.projection == CAMERA_ORTHOGRAPHIC)
            {
                SwitchToPerspective();
            }
        }
        if (IsKeyPressed(KEY_M)) {
            maskMode = (maskMode + 1) % 4;
        }

        // Update renderers with current camera and mode
        sceneRenderer.SetCamera(camera);
        sceneRenderer.SetCameraMode(cameraMode);
        infoBoxRenderer.SetCamera(camera);
        infoBoxRenderer.SetCameraMode(cameraMode);
    }

    void SwitchToOrthographic()
    {
        cameraMode = CAMERA_THIRD_PERSON;
        camera.position = Vector3{ 0.0f, 2.0f, -100.0f };
        camera.target = Vector3{ 0.0f, 2.0f, 0.0f };
        camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        camera.projection = CAMERA_ORTHOGRAPHIC;
        camera.fovy = 20.0f;
        CameraYaw(&camera, -135 * DEG2RAD, true);
        CameraPitch(&camera, -45 * DEG2RAD, true, true, false);
    }

    void SwitchToPerspective()
    {
        cameraMode = CAMERA_THIRD_PERSON;
        camera.position = Vector3{ 0.0f, 2.0f, 10.0f };
        camera.target = Vector3{ 0.0f, 2.0f, 0.0f };
        camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
        camera.projection = CAMERA_PERSPECTIVE;
        camera.fovy = 60.0f;
    }

    void Run()
    {
        Initialize();

        while (!WindowShouldClose())
        {
            time += GetFrameTime();
            HandleInput();

            UpdateCamera(&camera, cameraMode);

            BeginTextureMode(maskTex);
            cubeRenderer.Draw();
            EndTextureMode();

            BeginTextureMode(sceneTex);
            sceneRenderer.Draw();
            EndTextureMode();

            BeginDrawing();
            // NOTE: Render texture must be y-flipped due to default OpenGL coordinates (left-bottom)
            if (maskMode == 0) {
                DrawTextureRec(backgroundTex.texture, { 0, 0, (float)sceneTex.texture.width, (float)-sceneTex.texture.height }, { 0, 0 }, WHITE);
                //BeginBlendMode(BLEND_ALPHA);
                BeginShaderMode(maskShader.shader);
                maskShader.setMask(maskTex.texture);
                DrawTextureRec(sceneTex.texture, { 0, 0, (float)sceneTex.texture.width, (float)-sceneTex.texture.height }, { 0, 0 }, WHITE);
                //EndBlendMode();
                EndShaderMode();
            }
            else if (maskMode == 1)
            {
                DrawTextureRec(backgroundTex.texture, { 0, 0, (float)sceneTex.texture.width, (float)-sceneTex.texture.height }, { 0, 0 }, WHITE);
            }
            else if (maskMode == 2)
            {
                DrawTextureRec(sceneTex.texture, { 0, 0, (float)sceneTex.texture.width, (float)-sceneTex.texture.height }, { 0, 0 }, WHITE);
            }
            else if (maskMode == 3)
            {
                DrawTextureRec(maskTex.texture, { 0, 0, (float)sceneTex.texture.width, (float)-sceneTex.texture.height }, { 0, 0 }, WHITE);
            }
            infoBoxRenderer.Draw();
            EndDrawing();
        }

        CloseWindow();
    }
};

int main()
{
    MaskDemoMain demo;
    demo.Run();
    return 0;
}