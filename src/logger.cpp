#include "logger.hpp"
#include <cstdio>
#include <cstring>
#include <cassert>

Logger* Logger::instance_ = nullptr;

Logger* Logger::create() {
    if (!instance_) instance_ = new Logger();
    return instance_;
}

Logger* Logger::instance() {
    assert(instance_ != nullptr);
    return instance_;
}

Logger::Logger() {
    open();
}

Logger::~Logger() {
    if (file_) fclose(file_);
}

void Logger::open() {
    char buf[100];
    snprintf(buf, sizeof(buf), "emulator%d.log", file_num_);
    file_num_++;
    file_ = fopen(buf, "w");
}

void Logger::log(const char* message, bool to_console) {
    if (file_) {
        long long size = ftell(file_);
        if (size >= (30 * 1024 * 1024)) {
            fclose(file_);
            open();
        }
        fputs(message, file_);
        fputs("\n", file_);
    }
    if (to_console) {
        printf("%s\n", message);
    }
}
