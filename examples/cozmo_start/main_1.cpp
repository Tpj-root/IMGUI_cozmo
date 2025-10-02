#include <cmath>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl2.h"
#include <stdio.h>
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <GLFW/glfw3.h>

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int, char**)
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) return 1;

    GLFWwindow* window = glfwCreateWindow(1280, 800, "ImGui Animation Example", nullptr, nullptr);
    if (window == nullptr) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();

    ImVec4 clear_color = ImVec4(0.1f, 0.1f, 0.1f, 1.0f);

    float t = 0.0f;
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        t += 0.02f; // time increment

        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Animation Window");
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();

        // --------------------
        // Moving Circle Animation
        float cx = p.x + 100 + 100 * sinf(t);
        float cy = p.y + 100;
        draw_list->AddCircleFilled(ImVec2(cx, cy), 30.0f, IM_COL32(0, 255, 0, 255));

        // --------------------
        // Growing/Shrinking Rectangle
        float rect_w = 50 + 30 * sinf(t * 2.0f);
        float rect_h = 50 + 30 * cosf(t * 2.0f);
        draw_list->AddRectFilled(ImVec2(p.x + 250, p.y + 70),
                                 ImVec2(p.x + 250 + rect_w, p.y + 70 + rect_h),
                                 IM_COL32(255, 0, 0, 255));

        // --------------------
        // Round Face with Blinking Eyes
        ImVec2 face_center = ImVec2(p.x + 450, p.y + 100);
        float face_radius = 50;
        draw_list->AddCircleFilled(face_center, face_radius, IM_COL32(255, 255, 0, 255));

        // Eyes (blink)
        bool blink = ((int)(t * 2.0f) % 2 == 0); // toggles every ~0.5 sec
        float eye_offset_x = 20, eye_offset_y = 15, eye_radius = 5;
        if (blink) eye_radius = 1; // nearly closed
        draw_list->AddCircleFilled(ImVec2(face_center.x - eye_offset_x, face_center.y - eye_offset_y),
                                   eye_radius, IM_COL32(0, 0, 0, 255));
        draw_list->AddCircleFilled(ImVec2(face_center.x + eye_offset_x, face_center.y - eye_offset_y),
                                   eye_radius, IM_COL32(0, 0, 0, 255));

        // Mouth
        draw_list->AddBezierCubic(ImVec2(face_center.x - 20, face_center.y + 20),
                                  ImVec2(face_center.x - 10, face_center.y + 35),
                                  ImVec2(face_center.x + 10, face_center.y + 35),
                                  ImVec2(face_center.x + 20, face_center.y + 20),
                                  IM_COL32(0, 0, 0, 255), 3.0f, 16);

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
