#include "ImGuiGrid.h"
#include <cmath>

ImGuiGrid::ImGuiGrid(int w, int h) : width(w), height(h), t(0.0f) {}

// Update animation timer
void ImGuiGrid::Update(float dt) { t += dt; }

// Draw optional grid lines (every 20 pixels)
void ImGuiGrid::DrawGrid() {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();

    for (int x = 0; x <= width; x += 20)
        draw_list->AddLine(ImVec2(pos.x + x, pos.y), ImVec2(pos.x + x, pos.y + height), IM_COL32(128,128,128,50));
    for (int y = 0; y <= height; y += 20)
        draw_list->AddLine(ImVec2(pos.x, pos.y + y), ImVec2(pos.x + width, pos.y + y), IM_COL32(128,128,128,50));
}

// Circle (animated example: horizontal sinusoidal movement)
void ImGuiGrid::DrawCircle(const ImVec2& pos, float radius, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float x = screen_pos.x + pos.x + 20 * sinf(t*2.0f);
    draw_list->AddCircleFilled(ImVec2(x, screen_pos.y + pos.y), radius, color);
}

// Rectangle (animated example: grow/shrink)
void ImGuiGrid::DrawRect(const ImVec2& pos, float w, float h, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float w2 = w + 10 * sinf(t*3.0f);
    float h2 = h + 10 * cosf(t*3.0f);
    draw_list->AddRectFilled(ImVec2(screen_pos.x + pos.x, screen_pos.y + pos.y),
                             ImVec2(screen_pos.x + pos.x + w2, screen_pos.y + pos.y + h2),
                             color);
}

// Square (animated example: pulse)
void ImGuiGrid::DrawSquare(const ImVec2& pos, float size, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
    float s = size + 5 * sinf(t*4.0f);
    draw_list->AddRectFilled(ImVec2(screen_pos.x + pos.x, screen_pos.y + pos.y),
                             ImVec2(screen_pos.x + pos.x + s, screen_pos.y + pos.y + s),
                             color);
}
