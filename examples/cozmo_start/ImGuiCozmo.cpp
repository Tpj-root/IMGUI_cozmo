#include "ImGuiCozmo.h"
#include <cmath>

ImGuiCozmo::ImGuiCozmo() : t(0.0f) {}

// Update the internal animation timer
void ImGuiCozmo::Update(float dt) {
    t += dt;
}

// not moveing
// Draw a circle moving left and right
//void ImGuiCozmo::DrawMovingCircle(const ImVec2& origin, float radius, ImU32 color) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//    float x = origin.x + 100.0f * sinf(t);
//    draw_list->AddCircleFilled(ImVec2(x, origin.y), radius, color);
//}



// // pass the window origin to your library and use it inside for all drawing:
void ImGuiCozmo::DrawMovingCircle(const ImVec2& origin, float radius, ImU32 color) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    float x = pos.x + origin.x + 100.0f * sinf(t);
    draw_list->AddCircleFilled(ImVec2(x, pos.y + origin.y), 30.0f, IM_COL32(0,255,0,255));
}





// Draw rectangle that grows and shrinks
//void ImGuiCozmo::DrawAnimatedRect(const ImVec2& origin, ImU32 color) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//    float w = 50.0f + 30.0f * sinf(t * 2.0f);
//    float h = 50.0f + 30.0f * cosf(t * 2.0f);
//    draw_list->AddRectFilled(origin, ImVec2(origin.x + w, origin.y + h), color);
//}


void ImGuiCozmo::DrawAnimatedRect(const ImVec2& origin, ImU32 color) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos(); // top-left of current window

    float w = 50.0f + 30.0f * sinf(t * 2.0f);
    float h = 50.0f + 30.0f * cosf(t * 2.0f);

    // Add window-relative position
    draw_list->AddRectFilled(ImVec2(pos.x + origin.x, pos.y + origin.y),
                             ImVec2(pos.x + origin.x + w, pos.y + origin.y + h),
                             color);
}







// Draw a face with blinking eyes and smile
//void ImGuiCozmo::DrawFace(const ImVec2& center, float radius) {
//    ImDrawList* draw_list = ImGui::GetWindowDrawList();
//
//    // Face circle
//    draw_list->AddCircleFilled(center, radius, IM_COL32(255, 255, 0, 255));
//
//    // Blink eyes
//    bool blink = ((int)(t*2.0f) % 2 == 0);
//    float eye_r = blink ? 1.0f : 5.0f;
//    draw_list->AddCircleFilled(ImVec2(center.x-20, center.y-15), eye_r, IM_COL32(0,0,0,255));
//    draw_list->AddCircleFilled(ImVec2(center.x+20, center.y-15), eye_r, IM_COL32(0,0,0,255));
//
//    // Smile
//    draw_list->AddBezierCubic(ImVec2(center.x-20, center.y+20),
//                              ImVec2(center.x-10, center.y+35),
//                              ImVec2(center.x+10, center.y+35),
//                              ImVec2(center.x+20, center.y+20),
//                              IM_COL32(0,0,0,255), 3.0f, 16);
//}



void ImGuiCozmo::DrawFace(const ImVec2& center, float radius) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos(); // window top-left

    ImVec2 face_center(pos.x + center.x, pos.y + center.y);

    // Face circle
    draw_list->AddCircleFilled(face_center, radius, IM_COL32(255, 255, 0, 255));

    // Blink eyes
    bool blink = ((int)(t * 2.0f) % 2 == 0);
    float eye_r = blink ? 1.0f : 5.0f;
    draw_list->AddCircleFilled(ImVec2(face_center.x - 20, face_center.y - 15), eye_r, IM_COL32(0, 0, 0, 255));
    draw_list->AddCircleFilled(ImVec2(face_center.x + 20, face_center.y - 15), eye_r, IM_COL32(0, 0, 0, 255));

    // Smile
    draw_list->AddBezierCubic(ImVec2(face_center.x - 20, face_center.y + 20),
                              ImVec2(face_center.x - 10, face_center.y + 35),
                              ImVec2(face_center.x + 10, face_center.y + 35),
                              ImVec2(face_center.x + 20, face_center.y + 20),
                              IM_COL32(0, 0, 0, 255), 3.0f, 16);
}
