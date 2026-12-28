#include "platform/sdl/SdlInput.hpp"

namespace soft3d::platform {

Key TranslateSdlKey(SDL_Keycode key, int controlOrientation)
{
    Key translated;
    switch (key) {
    case SDLK_LEFT:
    case SDLK_A:
        translated = Key::Left;
        break;
    case SDLK_RIGHT:
    case SDLK_D:
        translated = Key::Right;
        break;
    case SDLK_UP:
    case SDLK_W:
        translated = Key::Up;
        break;
    case SDLK_DOWN:
    case SDLK_S:
        translated = Key::Down;
        break;
    case SDLK_1:
        translated = Key::Number1;
        break;
    case SDLK_2:
        translated = Key::Number2;
        break;
    case SDLK_3:
        translated = Key::Number3;
        break;
    case SDLK_4:
        translated = Key::Number4;
        break;
    case SDLK_5:
        translated = Key::Number5;
        break;
    case SDLK_6:
        translated = Key::Number6;
        break;
    case SDLK_7:
        translated = Key::Number7;
        break;
    case SDLK_8:
        translated = Key::Number8;
        break;
    case SDLK_9:
        translated = Key::Number9;
        break;
    case SDLK_0:
        translated = Key::Number0;
        break;
    case SDLK_ASTERISK:
    case SDLK_KP_MULTIPLY:
    case SDLK_M:
        translated = Key::Asterisk;
        break;
    case SDLK_Q:
        translated = Key::SoftLeft;
        break;
    case SDLK_E:
        translated = Key::SoftRight;
        break;
    case SDLK_RETURN:
    case SDLK_KP_ENTER:
    case SDLK_SPACE:
        translated = Key::Accept;
        break;
    default:
        return Key::None;
    }

    if (controlOrientation == 1) {
        switch (translated) {
        case Key::Up:
            return Key::Left;
        case Key::Right:
            return Key::Up;
        case Key::Down:
            return Key::Right;
        case Key::Left:
            return Key::Down;
        default:
            break;
        }
    } else if (controlOrientation == 2) {
        switch (translated) {
        case Key::Up:
            return Key::Right;
        case Key::Right:
            return Key::Down;
        case Key::Down:
            return Key::Left;
        case Key::Left:
            return Key::Up;
        default:
            break;
        }
    }
    return translated;
}

namespace {

Key TranslateEventKey(const SDL_Event& event, int controlOrientation)
{
    return event.key.key == SDLK_8 && (event.key.mod & SDL_KMOD_SHIFT) != 0
        ? Key::Asterisk : TranslateSdlKey(event.key.key, controlOrientation);
}

} // namespace

void SdlInput::Clear()
{
    pressedKeys.fill(Key::None);
    lastKeyDownFrames.fill(0);
}

void SdlInput::ProcessEvent(Input& input, const SDL_Event& event, int controlOrientation)
{
    if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        Clear();
        input.ClearKey();
        return;
    }
    if (event.type != SDL_EVENT_KEY_DOWN && event.type != SDL_EVENT_KEY_UP) {
        return;
    }

    const int scancode = static_cast<int>(event.key.scancode);
    const bool validScancode = scancode >= 0 && scancode < SDL_SCANCODE_COUNT;
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.repeat) {
            return;
        }
        const Key key = TranslateEventKey(event, controlOrientation);
        if (validScancode) {
            pressedKeys[scancode] = key;
            lastKeyDownFrames[scancode] = frameCounter;
        }
        input.KeyDown(key, true);
    } else {
        Key key = TranslateEventKey(event, controlOrientation);
        if (validScancode && pressedKeys[scancode] != Key::None) {
            key = pressedKeys[scancode];
        }
        input.KeyUp(key, true);
        if (validScancode) {
            pressedKeys[scancode] = Key::None;
        }
    }
}

void SdlInput::UpdateHeld(Input& input)
{
    for (int scancode = 0; scancode < SDL_SCANCODE_COUNT; ++scancode) {
        const Key key = pressedKeys[scancode];
        if (key != Key::None && lastKeyDownFrames[scancode] != frameCounter) {
            input.KeyDown(key, true);
            lastKeyDownFrames[scancode] = frameCounter;
        }
    }
    ++frameCounter;
}

} // namespace soft3d::platform
