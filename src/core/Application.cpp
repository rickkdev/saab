#include "Application.hpp"
#include "GameLoop.hpp"
#include "input/InputManager.hpp"
#include "render/Renderer.hpp"

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

#include <iostream>

namespace saab {

Application* Application::s_instance = nullptr;

Application::Application() {
    s_instance = this;
}

Application::~Application() {
    shutdown();
    s_instance = nullptr;
}

Application& Application::instance() {
    return *s_instance;
}

bool Application::init(const AppConfig& config) {
    m_config = config;

    if (!initSDL()) {
        std::cerr << "Failed to initialize SDL\n";
        return false;
    }

    if (!initOpenGL()) {
        std::cerr << "Failed to initialize OpenGL\n";
        return false;
    }

    if (!initImGui()) {
        std::cerr << "Failed to initialize ImGui\n";
        return false;
    }

    // Create subsystems
    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->init(m_config.windowWidth, m_config.windowHeight)) {
        std::cerr << "Failed to initialize Renderer\n";
        return false;
    }

    m_inputManager = std::make_unique<InputManager>();

    m_gameLoop = std::make_unique<GameLoop>(*m_inputManager, *m_renderer);

    m_running = true;
    m_showDebugUI = m_config.debugMode;

    std::cout << "Application initialized successfully\n";
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << "\n";
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << "\n";

    return true;
}

bool Application::initSDL() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return false;
    }

    // OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    // Create window
    Uint32 windowFlags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
    if (m_config.fullscreen) {
        windowFlags |= SDL_WINDOW_FULLSCREEN;
        m_fullscreen = true;
    }

    m_window = SDL_CreateWindow(
        m_config.windowTitle.c_str(),
        m_config.windowWidth,
        m_config.windowHeight,
        windowFlags
    );

    if (!m_window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        return false;
    }

    return true;
}

bool Application::initOpenGL() {
    m_glContext = SDL_GL_CreateContext(m_window);
    if (!m_glContext) {
        std::cerr << "SDL_GL_CreateContext failed: " << SDL_GetError() << "\n";
        return false;
    }

    SDL_GL_MakeCurrent(m_window, m_glContext);

    // VSync
    SDL_GL_SetSwapInterval(m_config.vsync ? 1 : 0);

    // Load OpenGL functions via glad2
    int gladVersion = gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
    if (!gladVersion) {
        std::cerr << "Failed to initialize GLAD\n";
        return false;
    }
    std::cout << "GLAD loaded OpenGL " << GLAD_VERSION_MAJOR(gladVersion)
              << "." << GLAD_VERSION_MINOR(gladVersion) << "\n";

    // Basic OpenGL state
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    return true;
}

bool Application::initImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Dark theme
    ImGui::StyleColorsDark();

    // Initialize backends
    ImGui_ImplSDL3_InitForOpenGL(m_window, m_glContext);
    ImGui_ImplOpenGL3_Init("#version 450");

    return true;
}

void Application::shutdown() {
    // Shutdown in reverse order of initialization
    m_gameLoop.reset();
    m_inputManager.reset();
    m_renderer.reset();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    if (m_glContext) {
        SDL_GL_DestroyContext(m_glContext);
        m_glContext = nullptr;
    }

    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    SDL_Quit();
}

void Application::run() {
    Timer frameTimer;
    Timer updateTimer;
    Timer renderTimer;

    while (m_running) {
        f64 frameStart = Timer::now();

        // Process SDL events
        processEvents();

        // Begin ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // Fixed timestep update
        updateTimer.reset();
        m_frameStats.ticksThisFrame = m_gameLoop->update();
        m_frameStats.updateTime = updateTimer.elapsed();

        // Render
        renderTimer.reset();
        render();
        m_frameStats.renderTime = renderTimer.elapsed();

        // Record frame timing
        f64 frameEnd = Timer::now();
        m_frameStats.recordFrame(frameEnd - frameStart);
    }
}

void Application::processEvents() {
    m_inputManager->beginFrame();

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
            case SDL_EVENT_QUIT:
                quit();
                break;

            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                quit();
                break;

            case SDL_EVENT_WINDOW_RESIZED:
                m_renderer->onWindowResize(event.window.data1, event.window.data2);
                break;

            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_MOUSE_MOTION:
                // Let input manager handle these
                m_inputManager->processEvent(event);
                break;
        }
    }

    m_inputManager->endFrame();

    // Toggle debug UI
    if (m_inputManager->isKeyPressed(SDL_SCANCODE_F1)) {
        m_showDebugUI = !m_showDebugUI;
    }

    // Toggle fullscreen
    if (m_inputManager->isKeyPressed(SDL_SCANCODE_F11)) {
        setFullscreen(!m_fullscreen);
    }

    // Quit on Escape (debug)
    if (m_inputManager->isKeyPressed(SDL_SCANCODE_ESCAPE)) {
        quit();
    }
}

void Application::render() {
    // Clear screen
    glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Render game
    m_gameLoop->render(m_frameStats.frameTime);

    // Render debug UI
    if (m_showDebugUI) {
        renderDebugUI();
    }

    // Render ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Swap buffers
    SDL_GL_SwapWindow(m_window);
}

void Application::renderDebugUI() {
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(280, 150), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Debug Info", &m_showDebugUI)) {
        ImGui::Text("FPS: %.1f", m_frameStats.fps);
        ImGui::Text("Frame Time: %.2f ms", m_frameStats.frameTime * 1000.0);
        ImGui::Text("Update Time: %.2f ms", m_frameStats.updateTime * 1000.0);
        ImGui::Text("Render Time: %.2f ms", m_frameStats.renderTime * 1000.0);
        ImGui::Text("Ticks/Frame: %d", m_frameStats.ticksThisFrame);
        ImGui::Separator();
        ImGui::Text("Tick: %llu", m_gameLoop->getCurrentTick());

        if (ImGui::Button("Reset Game")) {
            m_gameLoop->reset();
        }
    }
    ImGui::End();
}

void Application::quit() {
    m_running = false;
}

void Application::setWindowTitle(const std::string& title) {
    SDL_SetWindowTitle(m_window, title.c_str());
}

Vec2i Application::getWindowSize() const {
    int w, h;
    SDL_GetWindowSize(m_window, &w, &h);
    return Vec2i(w, h);
}

void Application::setFullscreen(bool fullscreen) {
    if (m_fullscreen == fullscreen) return;

    m_fullscreen = fullscreen;
    SDL_SetWindowFullscreen(m_window, fullscreen);

    if (!fullscreen) {
        SDL_SetWindowSize(m_window, m_config.windowWidth, m_config.windowHeight);
    }
}

} // namespace saab
