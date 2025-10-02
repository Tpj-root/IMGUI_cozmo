#include "ImGuiGrid.h"
#include <cmath>


ImGuiGrid::ImGuiGrid(int w, int h, float psize) : width(w), height(h), pixel_size(psize), t(0.0f) {}

void ImGuiGrid::Update(float dt) { t += dt; }

// Draw scaled grid
void ImGuiGrid::DrawGrid() {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();

    for (int x = 0; x <= width; ++x)
        draw_list->AddLine(ImVec2(pos.x + x*pixel_size, pos.y),
                           ImVec2(pos.x + x*pixel_size, pos.y + height*pixel_size),
                           IM_COL32(128,128,128,50));
    for (int y = 0; y <= height; ++y)
        draw_list->AddLine(ImVec2(pos.x, pos.y + y*pixel_size),
                           ImVec2(pos.x + width*pixel_size, pos.y + y*pixel_size),
                           IM_COL32(128,128,128,50));
}

// Circle
void ImGuiGrid::DrawCircle(const ImVec2& pos, float radius, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float x = screen_pos.x + pos.x*pixel_size + 10 * sinf(t*2.0f);
    float y = screen_pos.y + pos.y*pixel_size;
    draw_list->AddCircleFilled(ImVec2(x, y), radius, color);
}

// Rectangle
void ImGuiGrid::DrawRect(const ImVec2& pos, float w, float h, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float w2 = w * pixel_size + 5 * sinf(t*2.0f);
    float h2 = h * pixel_size + 5 * cosf(t*2.0f);
    draw_list->AddRectFilled(ImVec2(screen_pos.x + pos.x*pixel_size, screen_pos.y + pos.y*pixel_size),
                             ImVec2(screen_pos.x + pos.x*pixel_size + w2, screen_pos.y + pos.y*pixel_size + h2),
                             color);
}

// Square
void ImGuiGrid::DrawSquare(const ImVec2& pos, float size, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float s = size*pixel_size + 5 * sinf(t*3.0f);
    draw_list->AddRectFilled(ImVec2(screen_pos.x + pos.x*pixel_size, screen_pos.y + pos.y*pixel_size),
                             ImVec2(screen_pos.x + pos.x*pixel_size + s, screen_pos.y + pos.y*pixel_size + s),
                             color);
}


//DrawPixel
void ImGuiGrid::DrawPixel(const ImVec2& pos, float size, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();

    // scale the pixel size
    float s = size * pixel_size;
    draw_list->AddRectFilled(
        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
        ImVec2(screen_pos.x + pos.x * pixel_size + s, screen_pos.y + pos.y * pixel_size + s),
        color
    );
}



void ImGuiGrid::DrawMatrixAni(const ImVec2& pos, float size, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();

    // Square area boundaries in grid units
    int square_size = (int)size;

    for (int x = 0; x < square_size; ++x) {
        // Simple falling effect: offset Y by time (t)
        int y = (int)(fmod(t * 20 + x * 7, square_size));

        // Draw a single pixel in the square area
        draw_list->AddRectFilled(
            ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + y) * pixel_size),
            ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + y + 1) * pixel_size),
            color
        );
    }

    // Outline the square area
    draw_list->AddRect(
        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
        ImVec2(screen_pos.x + (pos.x + square_size) * pixel_size, screen_pos.y + (pos.y + square_size) * pixel_size),
        IM_COL32(128,128,128,200)
    );
}
