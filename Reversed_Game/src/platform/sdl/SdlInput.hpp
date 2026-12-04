#pragma once

#include "soft3d/Input.hpp"

#include <SDL3/SDL.h>

#include <array>

namespace soft3d::platform {

Key TranslateSdlKey(SDL_Keycode key, int controlOrientation = 0);

class SdlInput {
public:
    void Clear();
    void ProcessEvent(Input& input, const SDL_Event& event, int controlOrientation = 0);

private:
    std::array<Key, SDL_SCANCODE_COUNT> pressedKeys{};
};

} // namespace soft3d::platform
