#include "master_system.hpp"
#include "tms9918a.hpp"
#include <cstdio>

static const int WINDOW_WIDTH = 256;
static const int WINDOW_HEIGHT = 192;
static const int SCREEN_SCALE = 1;

MasterSystem::MasterSystem() = default;
MasterSystem::~MasterSystem() {
    if (texture_) SDL_DestroyTexture(texture_);
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
}

bool MasterSystem::create_window() {
    width_ = WINDOW_WIDTH * SCREEN_SCALE;
    height_ = WINDOW_HEIGHT * SCREEN_SCALE;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    window_ = SDL_CreateWindow("Sega Master System",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               width_, height_, SDL_WINDOW_SHOWN);
    if (!window_) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer_) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window_);
        window_ = nullptr;
        return false;
    }

    texture_ = SDL_CreateTexture(renderer_,
                                  SDL_PIXELFORMAT_RGB24,
                                  SDL_TEXTUREACCESS_STREAMING,
                                  WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!texture_) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void MasterSystem::start_rom(const char* path) {
    emulator_.reset();
    emulator_.insert_cartridge(path);
}

void MasterSystem::begin_game(int fps, bool use_gfx_opt) {
    use_gfx_opt_ = use_gfx_opt;
    emulator_.set_gfx_opt(use_gfx_opt);
    game_loop(fps);
}

void MasterSystem::game_loop(int fps) {
    static unsigned int fps_time = 0;
    static int frame_count = 0;
    static bool first = true;

    bool quit = false;
    SDL_Event event;
    bool sync = (fps != -1);
    unsigned int time2 = SDL_GetTicks();

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            handle_input(event);
            if (event.type == SDL_QUIT) quit = true;
        }

        unsigned int current = SDL_GetTicks();

        if (sync && ((time2 + (1000 / fps)) < current)) {
            emulator_.update();
            render();
            time2 = current;

            if (first) { first = false; fps_time = SDL_GetTicks(); }
            unsigned int now = SDL_GetTicks();
            if ((fps_time + 1000) < now) {
                fps_time = now;
                frame_count = 0;
                emulator_.dump_clock_info();
            }
            frame_count++;
        } else if (!sync) {
            emulator_.update();
            render();
            if (first) { first = false; fps_time = SDL_GetTicks(); }
            frame_count++;
        }
    }
    SDL_Quit();
}

void MasterSystem::render() {
    if (!TMS9918A::frame_toggle || TMS9918A::screen_disabled) return;

    int w = SCREEN_SCALE * emulator_.graphics().width();
    int h = SCREEN_SCALE * emulator_.graphics().height();

    if (w != width_ || h != height_) {
        width_ = w; height_ = h;
        SDL_SetWindowSize(window_, width_, height_);
    }

    const Byte* screen = nullptr;
    int pitch = static_cast<int>(emulator_.graphics().width()) * 3;

    if (h == SCREEN_SCALE * TMS9918A::NUM_RES_VERTICAL)
        screen = emulator_.graphics().screen_standard[0][0];
    else if (h == SCREEN_SCALE * TMS9918A::NUM_RES_VERT_MED)
        screen = emulator_.graphics().screen_med[0][0];
    else
        screen = emulator_.graphics().screen_high[0][0];

    SDL_UpdateTexture(texture_, nullptr, screen, pitch);
    SDL_RenderClear(renderer_);
    SDL_RenderCopy(renderer_, texture_, nullptr, nullptr);
    SDL_RenderPresent(renderer_);
}

void MasterSystem::handle_input(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        int key = -1, player = 1;
        switch (event.key.keysym.sym) {
            case SDLK_a: key = 4; break;
            case SDLK_s: key = 5; break;
            case SDLK_RIGHT: key = 3; break;
            case SDLK_LEFT: key = 2; break;
            case SDLK_UP: key = 0; break;
            case SDLK_DOWN: key = 1; break;
            case SDLK_BACKSPACE: emulator_.reset_button(); break;
            case SDLK_KP_4: player = 2; key = 0; break;
            case SDLK_KP_6: player = 2; key = 1; break;
            case SDLK_KP_7: player = 2; key = 2; break;
            case SDLK_KP_9: player = 2; key = 3; break;
            case SDLK_KP_8: key = 6; break;
            case SDLK_KP_2: key = 7; break;
        }
        if (key != -1) emulator_.set_key_pressed(player, key);
    } else if (event.type == SDL_KEYUP) {
        int key = -1, player = 1;
        switch (event.key.keysym.sym) {
            case SDLK_a: key = 4; break;
            case SDLK_s: key = 5; break;
            case SDLK_RIGHT: key = 3; break;
            case SDLK_LEFT: key = 2; break;
            case SDLK_UP: key = 0; break;
            case SDLK_DOWN: key = 1; break;
            case SDLK_BACKSPACE: key = 4; player = 2; break;
            case SDLK_KP_4: player = 2; key = 0; break;
            case SDLK_KP_6: player = 2; key = 1; break;
            case SDLK_KP_7: player = 2; key = 2; break;
            case SDLK_KP_9: player = 2; key = 3; break;
            case SDLK_KP_8: key = 6; break;
            case SDLK_KP_2: key = 7; break;
        }
        if (key != -1) emulator_.set_key_released(player, key);
    }
}

Byte MasterSystem::read_memory_byte(int addr) {
    return emulator_.read_memory(static_cast<Word>(addr));
}
