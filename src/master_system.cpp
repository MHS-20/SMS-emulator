#include "master_system.hpp"
#include "tms9918a.hpp"
#include <cstdio>

static const int WINDOW_WIDTH = 256;
static const int WINDOW_HEIGHT = 192;
static const int SCREEN_SCALE = 2;

MasterSystem::MasterSystem() = default;
MasterSystem::~MasterSystem() {
    if (texture_) SDL_DestroyTexture(texture_);
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
}

bool MasterSystem::create_window() {
    width_ = WINDOW_WIDTH * SCREEN_SCALE;
    height_ = WINDOW_HEIGHT * SCREEN_SCALE;

    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    window_ = SDL_CreateWindow("Sega Master System",
                               SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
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
                char buf[255];
                snprintf(buf, sizeof(buf), "FPS %d", frame_count);
                SDL_SetWindowTitle(window_, buf);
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
    TMS9918A& vdp = emulator_.graphics();
    int raw_w = vdp.width();
    int raw_h = vdp.height();

    int scaled_w = raw_w * SCREEN_SCALE;
    int scaled_h = raw_h * SCREEN_SCALE;

    if (scaled_w != width_ || scaled_h != height_) {
        width_ = scaled_w; height_ = scaled_h;
        SDL_SetWindowSize(window_, scaled_w, scaled_h);
        if (texture_) SDL_DestroyTexture(texture_);
        texture_ = SDL_CreateTexture(renderer_,
                                      SDL_PIXELFORMAT_RGB24,
                                      SDL_TEXTUREACCESS_STREAMING,
                                      raw_w, raw_h);
    }

    const Byte* screen = nullptr;
    if (raw_h == TMS9918A::NUM_RES_VERTICAL)
        screen = vdp.screen_standard[0][0];
    else if (raw_h == TMS9918A::NUM_RES_VERT_MED)
        screen = vdp.screen_med[0][0];
    else
        screen = vdp.screen_high[0][0];

    int pitch = raw_w * 3;

    SDL_Rect src = {0, 0, raw_w, raw_h};
    SDL_Rect dst = {0, 0, scaled_w, scaled_h};

    SDL_UpdateTexture(texture_, &src, screen, pitch);
    SDL_RenderClear(renderer_);
    SDL_RenderCopy(renderer_, texture_, &src, &dst);
    SDL_RenderPresent(renderer_);
}

void MasterSystem::handle_input(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        int key = -1, player = 1;
        switch (event.key.keysym.sym) {
            case SDLK_a: key = 5; break;
            case SDLK_s: key = 4; break;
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
            case SDLK_a: key = 5; break;
            case SDLK_s: key = 4; break;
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
