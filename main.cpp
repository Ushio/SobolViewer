#include "pr.hpp"
#include <iostream>
#include <memory>
#include "sobol.h"


int main() {
    using namespace pr;

    Config config;
    config.ScreenWidth = 1920;
    config.ScreenHeight = 1080;
    config.SwapInterval = 1;
    Initialize(config);

    Camera3D camera;
    camera.origin = { 4, 4, 4 };
    camera.lookat = { 0, 0, 0 };
    camera.zUp = true;

    double e = GetElapsedTime();

    int p = 123;
    int samples = 1000;

    while (pr::NextFrame() == false) {
        if (IsImGuiUsingMouse() == false) {
            UpdateCameraBlenderLike(&camera);
        }

        ClearBackground(0.1f, 0.1f, 0.1f, 1);

        BeginCamera(camera);

        PushGraphicState();
        DrawGrid(GridAxis::XY, 1.0f, 10, { 128, 128, 128 });
        DrawXYZAxis(1.0f);

        for (int i = 0; i < samples; i++)
        {
            float x, y;
            sobol::shuffled_scrambled_sobol_2d(&x, &y, i, p, 178, 103);

            DrawPoint({ x, y, 0 }, { 255, 255, 255 }, 3);
        }


        PopGraphicState();
        EndCamera();

        BeginImGui();

        ImGui::SetNextWindowSize({ 500, 800 }, ImGuiCond_Once);
        ImGui::Begin("Panel");
        ImGui::Text("fps = %f", GetFrameRate());
        ImGui::InputInt("p", &p);
        ImGui::InputInt("samples", &samples);

        ImGui::End();

        EndImGui();
    }

    pr::CleanUp();
}
