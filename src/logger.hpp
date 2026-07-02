#pragma once

#include <cstdio>

class Logger {
public:
    static Logger* create();
    static Logger* instance();

    void log(const char* message, bool to_console);

    ~Logger();

private:
    Logger();
    void open();

    static Logger* instance_;
    FILE* file_{nullptr};
    int file_num_{1};
};
