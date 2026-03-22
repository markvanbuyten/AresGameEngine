#include <AresEngine.h>
#include <iostream>
#include "Input.h"
#include "Renderer.h"


class ThroughTheAges : public Ares::Application {
public:
    ThroughTheAges(){}
    ~ThroughTheAges(){}

    void OnStart() override {
        std::cout << "My Game started Ares Engine!" << std::endl;
    }
    float playerX = 100.0f;
    float playerY = 100.0f;

    void OnUpdate(float deltaTime) override {
        // Move the player
        if (Ares::Input::IsKeyPressed(0x44)) playerX += 5.0f; // D
        if (Ares::Input::IsKeyPressed(0x44)) playerX -= 5.0f; // A
        if (Ares::Input::IsKeyPressed(0x44)) playerY += 5.0f; // W
        if (Ares::Input::IsKeyPressed(0x44)) playerY -= 5.0f; // S

        // Color player (Ares Red)
        Ares::Renderer::DrawQuad(playerX, playerY, 50.0f, 50.0f, 0.8f, 0.1f, 0.1f);
        
        // Check if the Escape key (VK_ESCAPE) is pressed
        if (Ares::Input::IsKeyPressed(0x1B)) { // 0X1B is the hex code for Escape
            std::cout << "Escape pressed! Closing game.." << std::endl;
            Close(); // This calls the Close() method we added to Application
        }
    }

    void OnShutdown() override {
        std::cout << "The Game closed correctly." << std::endl;
    }

};

// The engine calls this to start the specific game
Ares::Application* Ares::CreateApplication() {
    return new ThroughTheAges();
}

// The actual entry point
int main()
{
    auto app = Ares::CreateApplication();
    app->Run();
    delete app;
    return 0;
}

