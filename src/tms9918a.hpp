#pragma once

#include "types.hpp"
#include "bit_utils.hpp"
#include <cstring>

class TMS9918A {
public:
    static const int NUM_RES_HORIZONTAL = 256;
    static const int NUM_RES_VERTICAL = 192;
    static const int NUM_NTSC_VERTICAL = 262;
    static const int NUM_PAL_VERTICAL = 313;
    static const int NUM_RES_VERT_MED = 224;
    static const int NUM_RES_VERT_HIGH = 240;
    static const int SCREEN_BLANK_COLOR = 1;
    static const int MACHINE_CLICKS_PER_SCANLINE = 684;

    TMS9918A();
    ~TMS9918A();

    void update(float cycles);
    void reset(bool is_pal);
    Byte read_vram(Byte addr);
    void write_vram(Byte addr, Byte data);
    void write_vdp_addr(Byte data);
    Byte read_data_port();
    void write_data_port(Byte data);
    Byte get_status();
    void reset_screen();
    Byte h_counter() const;
    Byte v_counter() const { return v_counter_; }
    bool is_requesting_interrupt() const { return request_interrupt_; }
    Word height() const { return height_; }
    Word width() const { return width_; }
    bool get_refresh();
    void dump_clock_info();
    void set_gfx_opt(bool use) { use_gfx_opt_ = use; }
    int reg1_bit6() const { return (vdp_regs_[1] >> 6) & 1; }

    Byte screen_standard[NUM_RES_VERTICAL][NUM_RES_HORIZONTAL][3];
    Byte screen_med[NUM_RES_VERT_MED][NUM_RES_HORIZONTAL][3];
    Byte screen_high[NUM_RES_VERT_HIGH][NUM_RES_HORIZONTAL][3];

    static bool screen_disabled;
    static bool frame_toggle;

private:
    Word address_reg() const;
    Byte code_reg() const;
    void increment_addr();
    void set_reg_data();
    void render();
    void render_opt();
    void render_sprites_mode2();
    void render_sprites_mode4();
    void render_bg_mode2();
    void render_bg_mode4();
    bool is_reg_bit_set(int reg, Byte bit);
    void set_sprite_overflow();
    void set_sprite_collision();
    Word sat_base() const;
    Word name_base() const;
    Byte color_shade(Byte val) const;
    Byte vdp_mode() const;
    void write_to_screen(Byte x, Byte y, Byte r, Byte g, Byte b);
    Byte pixel_color(Byte x, Byte y, int index) const;
    Byte v_jump() const;
    Byte v_jump_to() const;
    void draw_mode2_sprite(Word addr, Byte x, Byte line, Byte color);
    void set_mode2_illegal_sprites(Byte sprite);

    float running_cycles_{0};
    unsigned long clock_info_{0};
    Byte vram_[0x4000]{};
    Byte cram_[32]{};
    bool is_pal_{false};
    int num_scanlines_{NUM_NTSC_VERTICAL};
    bool is_vblank_{false};
    Byte status_{0};
    Word control_word_{0};
    Word temp_word_{0};
    bool is_second_ctrl_write_{false};
    Byte vdp_regs_[16]{};
    bool request_interrupt_{false};
    bool use_gfx_opt_{false};
    Byte v_counter_{0};
    Word h_counter_{0};
    bool v_counter_first_{false};
    Byte line_interrupt_{0};
    Byte v_scroll_{0};
    Byte read_buffer_{0};
    Word height_{NUM_RES_VERTICAL};
    Word width_{NUM_RES_HORIZONTAL};
    bool refresh_{false};
    int refresh_rate_per_sec_{0};
};

void get_old_style_color(Byte num, Byte& r, Byte& g, Byte& b);
