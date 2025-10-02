#pragma once
#include "imgui.h"

class ImGuiGrid {
public:
    ImGuiGrid(int width = 240, int height = 320);

    void Update(float dt); // update animation timer

    void DrawGrid(); // draw 240x320 pixel grid (optional lines)

    void DrawCircle(const ImVec2& pos, float radius, ImU32 color = IM_COL32(0,255,0,255));
    void DrawRect(const ImVec2& pos, float w, float h, ImU32 color = IM_COL32(255,0,0,255));
    void DrawSquare(const ImVec2& pos, float size, ImU32 color = IM_COL32(0,0,255,255));

private:
    int width, height;
    float t; // animation timer
};
