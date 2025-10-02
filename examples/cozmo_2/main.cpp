#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl2.h"
#include "ImGuiGrid.h"
#include <stdio.h>
#include <cmath>
#include <GLFW/glfw3.h>

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int, char**)
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) return 1;

    GLFWwindow* window = glfwCreateWindow(500, 650, "240x320 Grid Example", nullptr, nullptr);
    if (!window) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL2_Init();

    ImVec4 clear_color = ImVec4(0.1f,0.1f,0.1f,1.0f);

    ImGuiGrid grid(320, 240, 4.0f); // each pixel = 2x2 screen pixels

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        grid.Update(0.02f);

        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("240x320 Pixel Grid");

        grid.DrawGrid();
        grid.DrawCircle(ImVec2(60,60), 5);
        grid.DrawRect(ImVec2(120,60), 20, 10);
        grid.DrawSquare(ImVec2(180,60), 10);
        grid.DrawPixel(ImVec2(50, 50));            // single blue pixel at (50,50)
        grid.DrawPixel(ImVec2(60, 60), 2, IM_COL32(255,0,0,255)); // red 2×2 pixel

        grid.DrawMatrixAni(ImVec2(200, 200), 40);   // green matrix animation in a 40×40 square


        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0,0,display_w,display_h);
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
