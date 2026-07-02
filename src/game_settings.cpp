#include "game_settings.hpp"
#include "logger.hpp"
#include <fstream>
#include <cstring>
#include <cassert>

GameSettings* GameSettings::instance_ = nullptr;

GameSettings* GameSettings::create() {
    if (!instance_) instance_ = new GameSettings();
    return instance_;
}

GameSettings* GameSettings::singleton() {
    if (!instance_) {
        Logger::instance()->log("GameSettings::singleton called when instance_ is null", true);
        assert(false);
    }
    return instance_;
}

GameSettings::GameSettings() {
    settings_.clear();
}

GameSettings::~GameSettings() = default;

bool GameSettings::load(const std::string& path) {
    settings_.clear();

    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        Logger::instance()->log("Cannot find settings.ini", true);
        return false;
    }

    char buf[256];
    while (file.getline(buf, sizeof(buf))) {
        char ch = buf[0];
        if (ch == '\0' || ch == '*' || ch == '\r' || ch == '\n')
            continue;

        char* key = strtok(buf, ":");
        char* value = strtok(nullptr, "*");

        if (!key || !value) {
            Logger::instance()->log("settings.ini appears to be malformed", true);
            file.close();
            return false;
        }

        settings_[std::string(key)] = std::string(value);
    }

    file.close();
    return true;
}

std::string GameSettings::get(const std::string& key) const {
    auto it = settings_.find(key);
    if (it == settings_.end()) {
        std::string msg = "Could not find setting: " + key;
        Logger::instance()->log(msg.c_str(), true);
        return "";
    }
    return it->second;
}
