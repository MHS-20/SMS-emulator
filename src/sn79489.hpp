#pragma once

#include "types.hpp"
#include <SDL.h>

class SN79489 {
public:
    SN79489();
    ~SN79489();

    void write_data(unsigned long cycles, Byte data);
    void reset();
    void update(float cycles);
    void dump_clock_info();

private:
    enum Channel { CH_0, CH_1, CH_2, CH_3, CH_NUM };
    enum Tone { TONE_0, TONE_1, TONE_2, TONE_NOISE, TONE_NUM };
    enum Volume { VOL_0, VOL_1, VOL_2, VOL_3, VOL_NUM };

    static void sdl_callback(void* user_data, Uint8* buffer, int len);
    void handle_callback(Uint8* buffer, int len);
    void open_audio_device();

    static const unsigned int BUFFER_SIZE = 1024;
    static const int FREQUENCY = 44100;

    signed short buffer_[BUFFER_SIZE]{};
    Word tones_[TONE_NUM]{};
    Byte volume_[VOL_NUM]{};
    int counters_[CH_NUM]{};
    int polarity_[CH_NUM]{};
    Channel latched_channel_{CH_0};
    bool is_tone_latched_{true};
    int volume_table_[16]{};
    int current_pos_{0};
    float cycles_{0};
    Word lfsr_{0x8000};
    unsigned long clock_info_{0};
    float buffer_update_count_{0};
    float update_buffer_limit_{0};
};
