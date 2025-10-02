#include "ImGuiGrid.h"
#include <cmath>
#include <vector>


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



//void ImGuiGrid::DrawMatrixAni(const ImVec2& pos, float size, ImU32 color) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
//
//    // Square area boundaries in grid units
//    int square_size = (int)size;
//
//    for (int x = 0; x < square_size; ++x) {
//        //The speed is controlled by this part:
//        // Simple falling effect: offset Y by time (t)
//        int y = (int)(fmod(t * 100 + x * 7, square_size));
//
//        // Draw a single pixel in the square area
//        draw_list->AddRectFilled(
//            ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + y) * pixel_size),
//            ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + y + 1) * pixel_size),
//            color
//        );
//    }
//
//    // Outline the square area
//    draw_list->AddRect(
//        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
//        ImVec2(screen_pos.x + (pos.x + square_size) * pixel_size, screen_pos.y + (pos.y + square_size) * pixel_size),
//        IM_COL32(128,128,128,200)
//    );
//}


// Speed control
//// Global or member variable
//float matrix_speed = 50.0f; // default speed
//
//void ImGuiGrid::DrawMatrixAni(const ImVec2& pos, float size, ImU32 color) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
//
//    // Add speed control slider
//    ImGui::SliderFloat("Matrix Speed", &matrix_speed, 1.0f, 200.0f, "%.1f");
//
//    // Square area boundaries in grid units
//    int square_size = (int)size;
//
//    for (int x = 0; x < square_size; ++x) {
//        // Speed is now controlled by slider value
//        int y = (int)(fmod(t * matrix_speed + x * 7, square_size));
//
//        // Draw a single pixel in the square area
//        draw_list->AddRectFilled(
//            ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + y) * pixel_size),
//            ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + y + 1) * pixel_size),
//            color
//        );
//    }
//
//    // Outline the square area
//    draw_list->AddRect(
//        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
//        ImVec2(screen_pos.x + (pos.x + square_size) * pixel_size, screen_pos.y + (pos.y + square_size) * pixel_size),
//        IM_COL32(128,128,128,200)
//    );
//}




//// Global / static control
//float matrix_speed = 50.0f; // default speed
//float pixel_size   = 8.0f;  // size of each pixel
//
//void ImGuiGrid::DrawMatrixAni(const ImVec2& pos, float size, ImU32 color) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//    ImVec2 screen_pos = ImGui::GetCursorScreenPos();
//
//    // Add speed control slider
//    ImGui::SliderFloat("Matrix Speed", &matrix_speed, 5.0f, 300.0f, "%.1f");
//
//    // Square area boundaries in grid units
//    int square_size = (int)size;
//
//    for (int x = 0; x < square_size; ++x) {
//        // Falling position (speed controlled by slider)
//        int y = (int)(fmod(t * matrix_speed + x * 13, square_size));
//
//        // Head pixel (bright green)
//        ImU32 head_col = IM_COL32(180, 255, 180, 255);
//        draw_list->AddRectFilled(
//            ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + y) * pixel_size),
//            ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + y + 1) * pixel_size),
//            head_col
//        );
//
//        // Trail (darker green)
//        for (int k = 1; k < 6; ++k) {
//            int trail_y = (y - k + square_size) % square_size;
//            int fade    = 255 - k * 40; // fade each step
//            if (fade < 0) fade = 0;
//            ImU32 trail_col = IM_COL32(0, 255, 70, fade);
//
//            draw_list->AddRectFilled(
//                ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + trail_y) * pixel_size),
//                ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + trail_y + 1) * pixel_size),
//                trail_col
//            );
//        }
//    }
//
//    // Outline the square area
//    draw_list->AddRect(
//        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
//        ImVec2(screen_pos.x + (pos.x + square_size) * pixel_size, screen_pos.y + (pos.y + square_size) * pixel_size),
//        IM_COL32(128,128,128,200)
//    );
//}



// Globals
float matrix_speed = 50.0f;   // Speed control
int   drop_length  = 8;       // Drop trail length
float pixel_size   = 8.0f;    // Pixel size

// Random start offset for each column
std::vector<float> column_offsets;

void ImGuiGrid::DrawMatrixAni(const ImVec2& pos, float size, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 screen_pos = ImGui::GetCursorScreenPos();

    // Add control sliders
    ImGui::SliderFloat("Matrix Speed", &matrix_speed, 5.0f, 300.0f, "%.1f");
    ImGui::SliderInt("Drop Length", &drop_length, 2, 20);

    int square_size = (int)size;

    // Initialize random offsets (once)
    if (column_offsets.size() != (size_t)square_size) {
        column_offsets.resize(square_size);
        for (int x = 0; x < square_size; ++x)
            column_offsets[x] = (float)(rand() % square_size); // random start Y
    }

    for (int x = 0; x < square_size; ++x) {
        // Column-specific base Y (with random offset)
        int y = (int)(fmod(t * matrix_speed + column_offsets[x], square_size));

        // Draw vertical rain line with trail
        for (int k = 0; k < drop_length; ++k) {
            int drop_y = (y - k + square_size) % square_size;
            int fade   = 255 - (k * (200 / drop_length)); // fade relative to length
            if (fade < 0) fade = 0;

            ImU32 trail_col;
            if (k == 0) {
                // Head pixel (bright green)
                trail_col = IM_COL32(180, 255, 180, 255);
            } else {
                // Trail (faded green)
                trail_col = IM_COL32(0, 255, 70, fade);
            }

            draw_list->AddRectFilled(
                ImVec2(screen_pos.x + (pos.x + x) * pixel_size, screen_pos.y + (pos.y + drop_y) * pixel_size),
                ImVec2(screen_pos.x + (pos.x + x + 1) * pixel_size, screen_pos.y + (pos.y + drop_y + 1) * pixel_size),
                trail_col
            );
        }
    }

    // Outline area
    draw_list->AddRect(
        ImVec2(screen_pos.x + pos.x * pixel_size, screen_pos.y + pos.y * pixel_size),
        ImVec2(screen_pos.x + (pos.x + square_size) * pixel_size, screen_pos.y + (pos.y + square_size) * pixel_size),
        IM_COL32(128,128,128,200)
    );
}
