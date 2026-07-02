#include "sn79489.hpp"
#include "logger.hpp"
#include "emulator.hpp"
#include <cmath>
#include <cstring>

namespace { int parity(Byte data) { int c = bit_count(data, 4); return (c % 2 == 0) ? 0 : 1; } }

SN79489::SN79489() {
    const int max_vol = 8000;
    const double db_scale = 0.79432823;
    double vol = max_vol;
    for (int i = 0; i < 15; ++i) { volume_table_[i] = static_cast<int>(vol); vol *= db_scale; }
    volume_table_[15] = 0;
    reset();
    SDL_PauseAudio(1);

    const float cb_freq = (FREQUENCY / BUFFER_SIZE) + 1;
    const float clk_speed = 220000;
    float limit = clk_speed / cb_freq;
    limit /= BUFFER_SIZE;
    update_buffer_limit_ = limit;
}

SN79489::~SN79489() = default;

void SN79489::reset() {
    buffer_update_count_ = 0;
    memset(buffer_, 0, sizeof(buffer_));
    memset(tones_, 0, sizeof(tones_));
    memset(counters_, 0, sizeof(counters_));
    clock_info_ = 0;
    for (int i = 0; i < 4; i++) { volume_[i] = 0xF; polarity_[i] = 1; }
    latched_channel_ = CH_0;
    is_tone_latched_ = true;
    current_pos_ = 0;
    cycles_ = 0;
    lfsr_ = 0x8000;
    SDL_CloseAudio();
    open_audio_device();
}

void SN79489::open_audio_device() {
    SDL_AudioSpec spec;
    spec.freq = FREQUENCY;
    spec.format = AUDIO_S16SYS;
    spec.channels = 1;
    spec.silence = 0;
    spec.samples = BUFFER_SIZE;
    spec.size = 0;
    spec.callback = sdl_callback;
    spec.userdata = this;
    SDL_OpenAudio(&spec, nullptr);
    SDL_PauseAudio(0);
}

void SN79489::write_data(unsigned long /*cycles*/, Byte data) {
    if (test_bit(data, 7)) {
        int ch = (data >> 5) & 0x3;
        latched_channel_ = static_cast<Channel>(ch);
        is_tone_latched_ = !test_bit(data, 4);
        Byte ch_data = data & 0xF;

        if (is_tone_latched_) {
            if (static_cast<int>(latched_channel_) == TONE_NOISE) {
                tones_[TONE_NOISE] = ch_data;
                lfsr_ = 0x8000;
            } else {
                Word cur = tones_[latched_channel_];
                cur &= 0xFFF0;
                cur |= ch_data;
                tones_[latched_channel_] = cur;
            }
        } else {
            Byte cur = volume_[latched_channel_];
            cur &= 0xF0;
            cur |= ch_data;
            volume_[latched_channel_] = cur;
        }
    } else {
        Word ch_data = data & 0x3F;
        if (is_tone_latched_) {
            if (static_cast<int>(latched_channel_) == TONE_NOISE) {
                tones_[TONE_NOISE] = data & 0xF;
                lfsr_ = 0x8000;
            } else {
                Word cur = tones_[latched_channel_];
                Byte lo_nib = cur & 0xF;
                ch_data <<= 4;
                ch_data |= lo_nib;
                tones_[latched_channel_] = ch_data;
            }
        } else {
            volume_[latched_channel_] = data & 0xF;
        }
    }
}

void SN79489::sdl_callback(void* user_data, Uint8* buffer, int len) {
    static_cast<SN79489*>(user_data)->handle_callback(buffer, len);
}

void SN79489::handle_callback(Uint8* buffer, int len) {
    memcpy(buffer, buffer_, len);
    current_pos_ = 0;
}

void SN79489::update(float cycles_mac) {
    const int sample_rate = 16;
    cycles_mac /= sample_rate;
    cycles_ += cycles_mac;

    float fl = floorf(cycles_);
    clock_info_ += static_cast<unsigned long>(fl);
    cycles_ -= fl;
    buffer_update_count_ += fl;

    signed short tone = 0;

    for (int i = 0; i < static_cast<int>(CH_3); i++) {
        if (tones_[i] == 0) continue;
        counters_[i] -= static_cast<int>(fl);
        if (counters_[i] <= 0) {
            counters_[i] = tones_[i];
            polarity_[i] *= -1;
        }
        tone += volume_table_[volume_[i]] * polarity_[i];
    }

    if (tones_[TONE_NOISE] != 0) {
        counters_[TONE_NOISE] -= static_cast<int>(fl);
        if (counters_[TONE_NOISE] <= 0) {
            Word f = tones_[TONE_NOISE] & 0x3;
            int cnt = 0;
            switch (f) {
                case 0: cnt = 0x10; break;
                case 1: cnt = 0x20; break;
                case 2: cnt = 0x40; break;
                case 3: cnt = tones_[CH_2]; break;
            }
            counters_[TONE_NOISE] = cnt;
            polarity_[TONE_NOISE] *= -1;

            if (polarity_[TONE_NOISE] == 1) {
                bool is_white = test_bit(tones_[TONE_NOISE], 2);
                Byte tapped = bit_get_val(tones_[TONE_NOISE], 0);
                tapped |= static_cast<Byte>(bit_get_val(tones_[TONE_NOISE], 3) << 3);
                lfsr_ = static_cast<Word>((lfsr_ >> 1) | ((is_white ? parity(lfsr_ & tapped) : lfsr_ & 1) << 15));
            }
        }
        tone += volume_table_[volume_[TONE_NOISE]] * (lfsr_ & 1);
    }

    if (buffer_update_count_ >= update_buffer_limit_) {
        if (current_pos_ < static_cast<int>(BUFFER_SIZE))
            buffer_[current_pos_] = static_cast<signed short>(tone);
        current_pos_++;
        buffer_update_count_ = update_buffer_limit_ - buffer_update_count_;
    }
}

void SN79489::dump_clock_info() {
    char buf[255];
    snprintf(buf, sizeof(buf), "Sound Chip Clock Cycles Per Second: %lu", clock_info_);
    Logger::instance()->log(buf, false);
    clock_info_ = 0;
}
