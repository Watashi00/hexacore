#pragma once

#include "platform/Window.h"
#include <memory>

namespace Hexacore {
    class Application {
    public:
        Application();
        virtual ~Application();

        void Run();
    private:
        std::unique_ptr<Window> m_Window;
        bool m_Running = true;
    };
}
