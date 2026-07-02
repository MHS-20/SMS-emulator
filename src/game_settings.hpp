#pragma once

#include <map>
#include <string>

class GameSettings {
public:
    static GameSettings* create();
    static GameSettings* singleton();

    bool load(const std::string& path = "settings.ini");
    std::string get(const std::string& key) const;

    ~GameSettings();

private:
    GameSettings();
    static GameSettings* instance_;
    std::map<std::string, std::string> settings_;
};
