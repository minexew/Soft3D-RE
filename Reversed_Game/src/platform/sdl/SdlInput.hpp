#pragma once

#include "soft3d/Input.hpp"

#include <SDL3/SDL.h>

#include <array>
#include <cstdint>

namespace soft3d::platform {

Key TranslateSdlKey(SDL_Keycode key, int controlOrientation = 0);

class SdlInput {
public:
    void Clear();
    void ProcessEvent(Input& input, const SDL_Event& event, int controlOrientation = 0);
    void UpdateHeld(Input& input);

private:
    std::array<Key, SDL_SCANCODE_COUNT> pressedKeys{};
    std::array<uint64_t, SDL_SCANCODE_COUNT> lastKeyDownFrames{};
    uint64_t frameCounter = 1;
};

} // namespace soft3d::platform
