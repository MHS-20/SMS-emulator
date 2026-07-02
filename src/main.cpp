#include "logger.hpp"
#include "game_settings.hpp"
#include "master_system.hpp"
#include <cstdlib>

int main() {
    Logger::instance(); // init
    Logger* log = Logger::create();

    GameSettings* gs = GameSettings::create();
    gs->load();

    MasterSystem sms;
    sms.create_window();
    sms.start_rom(gs->get("ROMName").c_str());
    sms.begin_game(atoi(gs->get("TargetFPS").c_str()));

    delete gs;
    delete log;
    return 0;
}
