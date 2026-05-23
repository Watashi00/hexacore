#include "Input.h"

namespace Hexacore {
    bool Input::IsKeyPressed(int keycode) { return false; }
    bool Input::IsMouseButtonPressed(int button) { return false; }
    std::pair<float, float> Input::GetMousePosition() { return { 0.0f, 0.0f }; }
    float Input::GetMouseX() { return 0.0f; }
    float Input::GetMouseY() { return 0.0f; }
}
