#pragma once
#include "imgui.h"

class ImGuiCozmo {
public:
    ImGuiCozmo();

    // Call every frame to update animation timer
    void Update(float dt);

    // Draw a moving circle
    void DrawMovingCircle(const ImVec2& origin, float radius = 30.0f, ImU32 color = IM_COL32(0,255,0,255));

    // Draw a growing/shrinking rectangle
    void DrawAnimatedRect(const ImVec2& origin, ImU32 color = IM_COL32(255,0,0,255));

    // Draw a round face with blinking eyes
    void DrawFace(const ImVec2& center, float radius = 50.0f);

private:
    float t; // animation timer
};

