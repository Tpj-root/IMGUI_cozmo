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

    GLFWwindow* window = glfwCreateWindow(1280, 800, "ImGui Shapes Example", nullptr, nullptr);
    if (window == nullptr) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();

    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Shapes Window");

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos(); // top-left of window

        // Rectangle
        draw_list->AddRect(ImVec2(p.x + 20, p.y + 20), ImVec2(p.x + 120, p.y + 80), IM_COL32(255, 0, 0, 255));
        // Square
        draw_list->AddRectFilled(ImVec2(p.x + 140, p.y + 20), ImVec2(p.x + 200, p.y + 80), IM_COL32(0, 255, 0, 255));
        // Circle
        draw_list->AddCircle(ImVec2(p.x + 300, p.y + 50), 30.0f, IM_COL32(0, 0, 255, 255));
        // Right-angle triangle
        draw_list->AddTriangleFilled(ImVec2(p.x + 360, p.y + 20), ImVec2(p.x + 360, p.y + 80), ImVec2(p.x + 420, p.y + 80), IM_COL32(255, 255, 0, 255));
        // Polygon (hexagon)
        ImVec2 hex[6];
        float cx = p.x + 500, cy = p.y + 50, r = 30;
        for (int i = 0; i < 6; i++)
            hex[i] = ImVec2(cx + r * cosf(i * 3.14159f / 3), cy + r * sinf(i * 3.14159f / 3));
        draw_list->AddPolyline(hex, 6, IM_COL32(255, 0, 255, 255), true, 2.0f);

        // Line
        draw_list->AddLine(ImVec2(p.x + 20, p.y + 120), ImVec2(p.x + 120, p.y + 150), IM_COL32(0, 255, 255, 255), 2.0f);
        // Dotted line
        for (int i = 0; i < 100; i += 5)
            draw_list->AddLine(ImVec2(p.x + 140 + i, p.y + 120), ImVec2(p.x + 140 + i + 2, p.y + 120), IM_COL32(255, 128, 0, 255), 2.0f);
        // Pixel
        draw_list->AddRectFilled(ImVec2(p.x + 300, p.y + 120), ImVec2(p.x + 301, p.y + 121), IM_COL32(255, 255, 255, 255));

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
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
