#include "logger.hpp"
#include "game_settings.hpp"
#include "master_system.hpp"
#include <cstdlib>
#include <cstdio>

int main() {
    Logger* log = Logger::create();

    GameSettings* gs = GameSettings::create();
    if (!gs->load()) {
        fprintf(stderr, "Failed to load settings.ini\n");
        return 1;
    }

    std::string rom = gs->get("ROMName");
    if (rom.empty()) {
        fprintf(stderr, "No ROMName in settings.ini\n");
        return 1;
    }
    int fps = atoi(gs->get("TargetFPS").c_str());

    MasterSystem sms;
    if (!sms.create_window()) {
        fprintf(stderr, "Failed to create SDL window: %s\n", SDL_GetError());
        return 1;
    }

    sms.start_rom(rom.c_str());
    sms.begin_game(fps);

    delete gs;
    delete log;
    return 0;
}
