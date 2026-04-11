#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Renderer.h"
#include "Camera/Camera.h"
#include "Physics.h"
#include "BlackHole/BlackHole.h"
#include "Planet.h"
#include "Sun.h"
#include "Starfield.h"
#include <chrono>
#include <cstdio>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


// Global variables
Renderer* g_renderer = nullptr;
Camera* g_camera = nullptr;
Physics* g_physics = nullptr;
BlackHole* g_blackHole = nullptr;
Planet* g_planet = nullptr;
Sun* g_sun = nullptr;
Starfield* g_starfield = nullptr;
bool g_menuVisible = false;
int g_selectedMenuItem = 0;

void HandleInput(GLFWwindow* window, float deltaTime)
{
    // Check key states
    float moveSpeed = 20.0f; // Reduced from 50 for better control
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_camera->MoveForward(moveSpeed * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_camera->MoveBackward(moveSpeed * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_camera->MoveLeft(moveSpeed * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_camera->MoveRight(moveSpeed * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) g_camera->MoveUp(moveSpeed * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) g_camera->MoveDown(moveSpeed * deltaTime);
    
    // Camera rotation with arrow keys
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) g_camera->RotateYaw(-1.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) g_camera->RotateYaw(1.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) g_camera->RotatePitch(-1.0f * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) g_camera->RotatePitch(1.0f * deltaTime);
    
    // Toggle menu with H key
    static bool hPressed = false;
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
    {
        if (!hPressed)
        {
            g_menuVisible = !g_menuVisible;
            hPressed = true;
            if (g_menuVisible)
                printf("Menu enabled\n");
            else
                printf("Menu disabled\n");
        }
    }
    else
    {
        hPressed = false;
    }
    
    // Toggle menu with Insert key
    static bool insertPressed = false;
    if (glfwGetKey(window, GLFW_KEY_INSERT) == GLFW_PRESS)
    {
        if (!insertPressed)
        {
            g_menuVisible = !g_menuVisible;
            insertPressed = true;
            if (g_menuVisible)
                printf("Menu enabled\n");
            else
                printf("Menu disabled\n");
        }
    }
    else
    {
        insertPressed = false;
    }
    
    // Simple menu controls when visible
    if (g_menuVisible)
    {
        static float adjustmentSpeed = 1.0f;
        
        // Number keys to select item
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) g_selectedMenuItem = 0;
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) g_selectedMenuItem = 1;
        
        // Adjust values with +/- keys
        if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS)
        {
            switch (g_selectedMenuItem)
            {
                case 0: g_blackHole->SetRadius(g_blackHole->GetRadius() + adjustmentSpeed); break;
                case 1: g_blackHole->SetMass(g_blackHole->GetMass() + adjustmentSpeed * 10000.0f); break;
            }
        }
        if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS)
        {
            switch (g_selectedMenuItem)
            {
                case 0: g_blackHole->SetRadius(std::max(1.0f, g_blackHole->GetRadius() - adjustmentSpeed)); break;
                case 1: g_blackHole->SetMass(std::max(1000.0f, g_blackHole->GetMass() - adjustmentSpeed * 10000.0f)); break;
            }
        }
    }
}

void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    if (g_renderer)
    {
        g_renderer->Resize(width, height);
    }
}

void RenderImGuiUI()
{
    if (!g_menuVisible)
        return;
    
    ImGui::Begin("Black Hole Simulator Controls", &g_menuVisible);
    
    ImGui::Text("Controls:");
    ImGui::Text("- WASD: Move camera");
    ImGui::Text("- Arrow keys: Rotate camera");
    ImGui::Text("- Scroll wheel: Zoom");
    ImGui::Text("- H: Toggle this menu");
    ImGui::Separator();
    
    // Black Hole controls
    if (ImGui::CollapsingHeader("Black Hole", ImGuiTreeNodeFlags_DefaultOpen))
    {
        float bhRadius = g_blackHole->GetRadius();
        if (ImGui::SliderFloat("Radius", &bhRadius, 10.0f, 100.0f))
            g_blackHole->SetRadius(bhRadius);
        
        float bhMass = g_blackHole->GetMass();
        if (ImGui::SliderFloat("Mass", &bhMass, 100000.0f, 10000000.0f))
            g_blackHole->SetMass(bhMass);
        
        ImGui::Text("Drag sliders to adjust values");
    }
    
    ImGui::End();
}

void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    if (g_camera)
    {
        float zoomSpeed = 10.0f;
        if (yoffset > 0)
            g_camera->MoveForward(zoomSpeed);
        else
            g_camera->MoveBackward(zoomSpeed);
    }
}

int main()
{
    try
    {
        printf("=== BUILD TEST: If you see this, rebuild worked ===\n");
        printf("Black Hole Simulator starting...\n");
        
        // Initialize GLFW
        if (!glfwInit())
        {
            printf("ERROR: Failed to initialize GLFW\n");
            return -1;
        }
        printf("GLFW initialized successfully\n");
        
        // Create window
        const int width = 1280;
        const int height = 720;
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        
        GLFWwindow* window = glfwCreateWindow(width, height, "Black Hole Simulator", nullptr, nullptr);
        if (!window)
        {
            printf("ERROR: Failed to create GLFW window\n");
            glfwTerminate();
            return -1;
        }
        printf("GLFW window created successfully\n");
        
        glfwMakeContextCurrent(window);
        glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
        glfwSetScrollCallback(window, ScrollCallback);
        
        // Initialize ImGui
        printf("Initializing ImGui...\n");
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        ImGui::StyleColorsDark();
        
        if (!ImGui_ImplGlfw_InitForOpenGL(window, true))
        {
            printf("ERROR: Failed to initialize ImGui GLFW backend\n");
            glfwTerminate();
            return -1;
        }
        
        if (!ImGui_ImplOpenGL3_Init("#version 330"))
        {
            printf("ERROR: Failed to initialize ImGui OpenGL3 backend\n");
            ImGui_ImplGlfw_Shutdown();
            glfwTerminate();
            return -1;
        }
        printf("ImGui initialized successfully.\n");
        
        // Initialize systems
        printf("Initializing Renderer...\n");
        g_renderer = new Renderer();
        if (!g_renderer->Initialize(window, width, height))
        {
            delete g_renderer;
            glfwTerminate();
            return -1;
        }
        printf("Renderer initialized successfully.\n");
        
        printf("Initializing Camera...\n");
        g_camera = new Camera();
        g_camera->SetPosition(glm::vec3(20.0f, 20.0f, 40.0f));
        g_camera->SetLookAt(glm::vec3(0.0f, 0.0f, 0.0f));
        g_camera->SetProjection(45.0f, (float)width / (float)height, 0.1f, 10000.0f);
        g_camera->SetMode(CameraMode::FreeFly);
        printf("Camera initialized successfully.\n");
        
        printf("Initializing Black Hole...\n");
        g_blackHole = new BlackHole();
        g_blackHole->SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));
        g_blackHole->SetMass(1000000.0f);
        g_blackHole->SetRadius(10.0f);
        g_blackHole->SetColor(glm::vec3(0.0f, 0.0f, 0.0f));
        printf("Black Hole initialized successfully.\n");
        
        printf("Initializing Starfield...\n");
        g_starfield = new Starfield();
        g_starfield->Generate(2000, 1000.0f);
        printf("Starfield initialized successfully.\n");
        
        printf("Entering main loop...\n");
        
        // Main loop
        auto lastTime = std::chrono::high_resolution_clock::now();
        
        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            
            auto currentTime = std::chrono::high_resolution_clock::now();
            float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
            lastTime = currentTime;
            
            HandleInput(window, deltaTime);
            g_camera->Update(deltaTime);
            
            std::vector<Planet*> planets;
            g_renderer->Render(*g_camera, *g_blackHole, planets, *g_sun, *g_starfield);
            
            // Render ImGui UI
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
            RenderImGuiUI();
            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            
            // Display menu info in debug output
            if (g_menuVisible)
            {
                static int frameCount = 0;
                if (frameCount++ % 60 == 0)  // Print every 60 frames
                {
                    printf("=== MENU (Press H/INSERT to toggle) ===\n");
                    printf("1: Black Hole Radius: %.2f\n", g_blackHole->GetRadius());
                    printf("2: Black Hole Mass: %.0f\n", g_blackHole->GetMass());
                    printf("3: Planet Radius: %.2f\n", g_planet->GetRadius());
                    printf("4: Planet Mass: %.0f\n", g_planet->GetMass());
                    printf("5: Sun Radius: %.2f\n", g_sun->GetRadius());
                    printf("6: Sun Intensity: %.2f\n", g_sun->GetIntensity());
                    printf("7: Physics Time Scale: %.2f\n", g_physics->GetTimeScale());
                }
            }
        }
        
        // Cleanup
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        
        delete g_renderer;
        delete g_camera;
        delete g_blackHole;
        delete g_starfield;
        
        glfwTerminate();
        return 0;
    }
    catch (const std::exception& e)
    {
        printf("EXCEPTION: %s\n", e.what());
        return -1;
    }
    catch (...)
    {
        printf("UNKNOWN EXCEPTION\n");
        return -1;
    }
}
