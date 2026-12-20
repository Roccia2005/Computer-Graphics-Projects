#pragma once

#include <GLFW/glfw3.h>
#include <optional>

namespace VisitControls {
struct KeyBinding {
    int primary;
    std::optional<int> alternative{};
};

inline constexpr KeyBinding forward{GLFW_KEY_W, GLFW_KEY_UP};
inline constexpr KeyBinding backward{GLFW_KEY_S, GLFW_KEY_DOWN};
inline constexpr KeyBinding left{GLFW_KEY_A, GLFW_KEY_LEFT};
inline constexpr KeyBinding right{GLFW_KEY_D, GLFW_KEY_RIGHT};
inline constexpr KeyBinding crouch{GLFW_KEY_E};
inline constexpr KeyBinding reset{GLFW_KEY_R};
inline constexpr KeyBinding settings{GLFW_KEY_TAB};
inline constexpr KeyBinding escape{GLFW_KEY_ESCAPE};
}
