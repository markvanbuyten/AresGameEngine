#include <AresEngine.h>
#include <iostream>

class ThroughTheAges : public Ares::Application {
public:
    void OnStart() override {
        std::cout << "My Game started Ares Engine!" << std::endl;
    }

    void OnUpdate(float deltaTime) override {
        //Here the player movement, etc will be handled
    }

    void OnShutdown() override {
        std::cout << "The Game closed correctly." << std::endl;
    }
};

std::unique_ptr<Ares::Application> Ares::CreateApplication() {
    return std::make_unique<ThroughTheAges>();
}

int main()
{
    auto game = Ares::CreateApplication();
    game->Run();
    return 0;
}

