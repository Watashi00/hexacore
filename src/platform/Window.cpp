#include "Window.h"
#include "core/Logger.h"
#include <GLFW/glfw3.h>

namespace Hexacore {

    class WindowsWindow : public Window {
    public:
        WindowsWindow(const WindowProps& props) {
            Init(props);
        }

        virtual ~WindowsWindow() {
            Shutdown();
        }

        void OnUpdate() override {
            glfwPollEvents();
            if (glfwWindowShouldClose(m_Window)) {
                m_IsClosed = true;
            }
        }

        uint32_t GetWidth() const override { return m_Data.Width; }
        uint32_t GetHeight() const override { return m_Data.Height; }

        bool IsRunning() const override { return !m_IsClosed; }

    private:
        virtual void Init(const WindowProps& props) {
            m_Data.Title = props.Title;
            m_Data.Width = props.Width;
            m_Data.Height = props.Height;

            HEXA_CORE_INFO("Creating window ", props.Title, " (", props.Width, ", ", props.Height, ")");

            if (!s_GLFWInitialized) {
                int success = glfwInit();
                if (!success) {
                    HEXA_CORE_ERROR("Could not initialize GLFW!");
                }
                s_GLFWInitialized = true;
            }

            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // For Vulkan
            m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        }

        virtual void Shutdown() {
            glfwDestroyWindow(m_Window);
        }

    private:
        GLFWwindow* m_Window;
        bool m_IsClosed = false;

        struct WindowData {
            std::string Title;
            uint32_t Width, Height;
        };

        WindowData m_Data;
        static bool s_GLFWInitialized;
    };

    bool WindowsWindow::s_GLFWInitialized = false;

    std::unique_ptr<Window> Window::Create(const WindowProps& props) {
        return std::make_unique<WindowsWindow>(props);
    }
}
