#pragma once

#include "types.hpp"
#include "emulator.hpp"
#include <SDL.h>
#include <SDL_opengl.h>

class MasterSystem {
public:
    MasterSystem();
    ~MasterSystem();

    bool create_window();
    void start_rom(const char* path);
    void begin_game(int fps, bool use_gfx_opt = false);
    Byte read_memory_byte(int addr);

private:
    void init_gl();
    void render();
    void game_loop(int fps);
    void handle_input(const SDL_Event& event);

    Emulator emulator_;
    SDL_Window* window_{nullptr};
    SDL_GLContext gl_context_{nullptr};
    int width_{256};
    int height_{192};
    bool use_gfx_opt_{false};
};
