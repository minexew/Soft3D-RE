#include "platform/sdl/SdlInput.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

SDL_Event KeyEvent(SDL_EventType type, SDL_Keycode key, bool repeat = false)
{
    SDL_Event event{};
    event.type = type;
    event.key.key = key;
    event.key.scancode = SDL_GetScancodeFromKey(key, nullptr);
    event.key.repeat = repeat;
    return event;
}

void EndFrame(soft3d::Input& input)
{
    input.Update();
}

} // namespace

int main()
{
    try {
        using soft3d::Key;
        using soft3d::platform::TranslateSdlKey;
        CHECK(TranslateSdlKey(SDLK_LEFT) == Key::Left);
        CHECK(TranslateSdlKey(SDLK_A) == Key::Left);
        CHECK(TranslateSdlKey(SDLK_RIGHT) == Key::Right);
        CHECK(TranslateSdlKey(SDLK_D) == Key::Right);
        CHECK(TranslateSdlKey(SDLK_UP) == Key::Up);
        CHECK(TranslateSdlKey(SDLK_W) == Key::Up);
        CHECK(TranslateSdlKey(SDLK_DOWN) == Key::Down);
        CHECK(TranslateSdlKey(SDLK_S) == Key::Down);
        CHECK(TranslateSdlKey(SDLK_0) == Key::Number0);
        CHECK(TranslateSdlKey(SDLK_ASTERISK) == Key::Asterisk);
        CHECK(TranslateSdlKey(SDLK_KP_MULTIPLY) == Key::Asterisk);
        CHECK(TranslateSdlKey(SDLK_M) == Key::Asterisk);
        CHECK(TranslateSdlKey(SDLK_9) == Key::Number9);
        CHECK(TranslateSdlKey(SDLK_Q) == Key::SoftLeft);
        CHECK(TranslateSdlKey(SDLK_E) == Key::SoftRight);
        CHECK(TranslateSdlKey(SDLK_RETURN) == Key::Accept);
        CHECK(TranslateSdlKey(SDLK_KP_ENTER) == Key::Accept);
        CHECK(TranslateSdlKey(SDLK_SPACE) == Key::Accept);
        CHECK(TranslateSdlKey(SDLK_ESCAPE) == Key::None);

        CHECK(TranslateSdlKey(SDLK_UP, 1) == Key::Left);
        CHECK(TranslateSdlKey(SDLK_RIGHT, 1) == Key::Up);
        CHECK(TranslateSdlKey(SDLK_DOWN, 1) == Key::Right);
        CHECK(TranslateSdlKey(SDLK_LEFT, 1) == Key::Down);
        CHECK(TranslateSdlKey(SDLK_UP, 2) == Key::Right);
        CHECK(TranslateSdlKey(SDLK_RIGHT, 2) == Key::Down);
        CHECK(TranslateSdlKey(SDLK_DOWN, 2) == Key::Left);
        CHECK(TranslateSdlKey(SDLK_LEFT, 2) == Key::Up);
        CHECK(TranslateSdlKey(SDLK_W, 2) == Key::Right);
        CHECK(TranslateSdlKey(SDLK_6, 1) == Key::Number6);
        CHECK(TranslateSdlKey(SDLK_RETURN, 2) == Key::Accept);

        soft3d::Input input;
        soft3d::platform::SdlInput sdlInput;
        SDL_Event event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_LEFT);
        sdlInput.ProcessEvent(input, event);
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_1);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyFirstDown(Key::Left));
        CHECK(input.IsKeyFirstDown(Key::Number1));

        for (int i = 0; i < 20; ++i) {
            event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_LEFT, true);
            sdlInput.ProcessEvent(input, event);
        }
        CHECK(!input.IsKeyPress(Key::Left));
        CHECK(input.GetRepeatCount(Key::Left) == 0);
        CHECK(input.GetKeyState(Key::Left) == (soft3d::keyDown | soft3d::keyFirstDown));

        sdlInput.UpdateHeld(input);
        EndFrame(input);
        CHECK(input.IsKeyDown(Key::Left));
        CHECK(!input.IsKeyFirstDown(Key::Left));
        CHECK(!input.IsKeyPress(Key::Left));
        CHECK(input.GetRepeatCount(Key::Left) == 0);

        for (int frame = 1; frame <= 5; ++frame) {
            sdlInput.UpdateHeld(input);
            EndFrame(input);
            CHECK(input.IsKeyDown(Key::Left));
            CHECK(!input.IsKeyPress(Key::Left));
            CHECK(input.GetRepeatCount(Key::Left) == frame);
        }

        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_LEFT, true);
        sdlInput.ProcessEvent(input, event);
        sdlInput.ProcessEvent(input, event);
        CHECK(!input.IsKeyPress(Key::Left));
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        CHECK(input.IsKeyPress(Key::Left));
        CHECK(input.IsKeyDown(Key::Left));
        CHECK(input.GetRepeatCount(Key::Left) == 0);
        CHECK(input.GetKeyState(Key::Left) == (soft3d::keyDown | soft3d::keyPress));

        for (int frame = 0; frame < 30; ++frame) {
            if (frame % 2 == 0) {
                event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_LEFT, true);
                sdlInput.ProcessEvent(input, event);
            }
            sdlInput.UpdateHeld(input);
            EndFrame(input);
            CHECK(input.IsKeyPress(Key::Left));
            CHECK(input.IsKeyDown(Key::Left));
            CHECK(input.GetRepeatCount(Key::Left) == 0);
        }

        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_LEFT);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyClick(Key::Left));
        CHECK(!input.IsKeyPress(Key::Left));
        CHECK(!input.IsKeyDown(Key::Left));
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        CHECK(!input.IsKeyClick(Key::Left));
        CHECK(input.IsKeyUp(Key::Left));
        CHECK(input.GetKeyState(Key::Left) == soft3d::keyUp);
        CHECK(input.IsKeyDown(Key::Number1));

        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_8);
        event.key.mod = SDL_KMOD_SHIFT;
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyFirstDown(Key::Asterisk));
        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_8);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyClick(Key::Asterisk));
        CHECK(input.IsKeyUp(Key::Number8));
        sdlInput.UpdateHeld(input);
        EndFrame(input);

        sdlInput.Clear();
        input.ClearKey();
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
        sdlInput.ProcessEvent(input, event);
        for (int frame = 0; frame < 3; ++frame) {
            sdlInput.UpdateHeld(input);
            EndFrame(input);
        }
        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_SPACE);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyClick(Key::Accept));
        CHECK(!input.IsKeyPress(Key::Accept));
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        CHECK(input.IsKeyUp(Key::Accept));

        sdlInput.Clear();
        input.ClearKey();
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_RETURN);
        sdlInput.ProcessEvent(input, event);
        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_RETURN);
        sdlInput.ProcessEvent(input, event);
        sdlInput.UpdateHeld(input);
        CHECK(input.IsKeyClick(Key::Accept));
        EndFrame(input);
        CHECK(input.GetKeyState(Key::Accept) == soft3d::keyUp);

        sdlInput.Clear();
        input.ClearKey();
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_UP);
        sdlInput.ProcessEvent(input, event, 1);
        CHECK(input.IsKeyFirstDown(Key::Left));
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        for (int frame = 1; frame <= 6; ++frame) {
            event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_UP, true);
            sdlInput.ProcessEvent(input, event, 2);
            sdlInput.UpdateHeld(input);
            EndFrame(input);
            if (frame < 6) {
                CHECK(!input.IsKeyPress(Key::Left));
            }
        }
        CHECK(input.IsKeyPress(Key::Left));
        CHECK(input.IsKeyUp(Key::Right));
        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_UP);
        sdlInput.ProcessEvent(input, event, 2);
        CHECK(input.IsKeyClick(Key::Left));
        CHECK(input.IsKeyUp(Key::Right));
        sdlInput.UpdateHeld(input);
        EndFrame(input);

        sdlInput.Clear();
        input.ClearKey();
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_UP);
        sdlInput.ProcessEvent(input, event);
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_SPACE);
        sdlInput.ProcessEvent(input, event);
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        for (int frame = 1; frame <= 6; ++frame) {
            for (int repeat = 0; repeat < 3; ++repeat) {
                event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_UP, true);
                sdlInput.ProcessEvent(input, event);
            }
            sdlInput.UpdateHeld(input);
            EndFrame(input);
            if (frame < 6) {
                CHECK(!input.IsKeyPress(Key::Accept));
            } else {
                CHECK(input.IsKeyPress(Key::Accept));
            }
        }
        CHECK(input.IsKeyPress(Key::Up));
        event = KeyEvent(SDL_EVENT_KEY_UP, SDLK_UP);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyClick(Key::Up));
        CHECK(input.IsKeyPress(Key::Accept));
        CHECK(input.IsKeyDown(Key::Accept));

        event = KeyEvent(SDL_EVENT_WINDOW_FOCUS_LOST, SDLK_SPACE);
        sdlInput.ProcessEvent(input, event);
        CHECK(!input.IsAnyKeyDown());
        CHECK(!input.IsAnyKeyClick());
        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_SPACE, true);
        sdlInput.ProcessEvent(input, event);
        sdlInput.UpdateHeld(input);
        EndFrame(input);
        CHECK(!input.IsAnyKeyDown());

        event = KeyEvent(SDL_EVENT_KEY_DOWN, SDLK_ESCAPE);
        sdlInput.ProcessEvent(input, event);
        CHECK(input.IsKeyUp(Key::Accept));
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "SDL input tests passed\n";
    return 0;
}
