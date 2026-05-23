#include "core/Application.h"
#include "core/Logger.h"

int main() {
    Hexacore::Logger::Init();
    HEXA_CORE_INFO("Hexacore Engine Starting...");

    Hexacore::Application app;
    app.Run();

    return 0;
}
