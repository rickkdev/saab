#include "core/Application.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    std::cout << "=================================\n";
    std::cout << "  SAAB - Dungeon Crawler v0.1.0\n";
    std::cout << "=================================\n\n";

    saab::Application app;

    saab::AppConfig config;
    config.windowTitle = "SAAB - Dungeon Crawler";
    config.windowWidth = 1280;
    config.windowHeight = 720;
    config.vsync = true;
    config.debugMode = true;

    if (!app.init(config)) {
        std::cerr << "Failed to initialize application!\n";
        return 1;
    }

    app.run();

    std::cout << "\nApplication terminated normally.\n";
    return 0;
}
