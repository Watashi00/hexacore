#include "Application.h"
#include "Logger.h"

namespace Hexacore {
    Application::Application() {
        m_Window = Window::Create();
    }

    Application::~Application() {
    }

    void Application::Run() {
        HEXA_CORE_INFO("Application loop started.");
        while (m_Running) {
            m_Window->OnUpdate();
            
            if (!m_Window->IsRunning())
                m_Running = false;
        }
    }
}
