#pragma once

#include "Types.hpp"
#include "Timer.hpp"
#include <memory>
#include <string>

struct SDL_Window;

namespace saab {

// Forward declarations
class Renderer;
class InputManager;
class GameLoop;

struct AppConfig {
    std::string windowTitle = "SAAB - Dungeon Crawler";
    i32 windowWidth = constants::WINDOW_WIDTH;
    i32 windowHeight = constants::WINDOW_HEIGHT;
    bool fullscreen = false;
    bool vsync = true;
    bool debugMode = true;
};

class Application {
public:
    Application();
    ~Application();

    // Prevent copying
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Initialize the application
    bool init(const AppConfig& config = AppConfig{});

    // Main application loop
    void run();

    // Request application shutdown
    void quit();

    // Accessors
    bool isRunning() const { return m_running; }
    SDL_Window* getWindow() const { return m_window; }
    Renderer* getRenderer() const { return m_renderer.get(); }
    InputManager* getInputManager() const { return m_inputManager.get(); }
    const FrameStats& getFrameStats() const { return m_frameStats; }

    // Window management
    void setWindowTitle(const std::string& title);
    Vec2i getWindowSize() const;
    void setFullscreen(bool fullscreen);
    bool isFullscreen() const { return m_fullscreen; }

    // Singleton access (for convenience, but prefer passing references)
    static Application& instance();

private:
    bool initSDL();
    bool initOpenGL();
    bool initImGui();
    void shutdown();

    void processEvents();
    void update(f64 dt);
    void render();

    void renderDebugUI();

private:
    static Application* s_instance;

    SDL_Window* m_window = nullptr;
    void* m_glContext = nullptr;

    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<InputManager> m_inputManager;
    std::unique_ptr<GameLoop> m_gameLoop;

    AppConfig m_config;
    FrameStats m_frameStats;

    bool m_running = false;
    bool m_fullscreen = false;
    bool m_showDebugUI = true;
};

} // namespace saab
