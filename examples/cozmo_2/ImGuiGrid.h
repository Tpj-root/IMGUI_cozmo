#pragma once
#include "imgui.h"

class ImGuiGrid {
public:
    ImGuiGrid(int width = 240, int height = 320 , float pixel_size = 4.0f);

    void Update(float dt);

    void DrawGrid();
    void DrawCircle(const ImVec2& pos, float radius, ImU32 color = IM_COL32(0,255,0,255));
    void DrawRect(const ImVec2& pos, float w, float h, ImU32 color = IM_COL32(255,0,0,255));
    void DrawSquare(const ImVec2& pos, float size, ImU32 color = IM_COL32(0,0,255,255));
	//red
	//void DrawPixel(const ImVec2& pos, float size = 1.0f, ImU32 color = IM_COL32(0,0,255,255));
	//white
	void DrawPixel(const ImVec2& pos, float size = 1.0f, ImU32 color = IM_COL32(255,255,255,255));

    //DrawMatrixAni
    void DrawMatrixAni(const ImVec2& pos, float size, ImU32 color = IM_COL32(0,255,0,255));


private:
    int width, height;
    float pixel_size; // scale for each “pixel”
    float t;         // animation timer


};
