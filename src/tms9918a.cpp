#include "tms9918a.hpp"
#include "logger.hpp"
#include <cmath>
#include <cstring>
#include <cassert>
#include <cstdio>

bool TMS9918A::screen_disabled = true;
bool TMS9918A::frame_toggle = true;

void get_old_style_color(Byte num, Byte& r, Byte& g, Byte& b) {
    switch (num) {
        case 0: case 1: r = 0; g = 0; b = 0; break;
        case 2: r = 33; g = 200; b = 66; break;
        case 3: r = 94; g = 220; b = 120; break;
        case 4: r = 84; g = 85; b = 237; break;
        case 5: r = 125; g = 118; b = 252; break;
        case 6: r = 212; g = 82; b = 77; break;
        case 7: r = 66; g = 235; b = 245; break;
        case 8: r = 252; g = 85; b = 84; break;
        case 9: r = 255; g = 121; b = 120; break;
        case 0xA: r = 212; g = 193; b = 84; break;
        case 0xB: r = 230; g = 206; b = 84; break;
        case 0xC: r = 33; g = 176; b = 59; break;
        case 0xD: r = 201; g = 91; b = 186; break;
        case 0xE: r = 204; g = 204; b = 204; break;
        case 0xF: r = 255; g = 255; b = 255; break;
        default: Logger::instance()->log("Invalid mode 2 colour", true); assert(false); break;
    }
}

TMS9918A::TMS9918A()
    : is_pal_(true), num_scanlines_(NUM_NTSC_VERTICAL), is_vblank_(false),
      is_second_ctrl_write_(false), status_(0), request_interrupt_(false),
      v_scroll_(0), read_buffer_(0), width_(NUM_RES_HORIZONTAL), height_(NUM_RES_VERTICAL),
      temp_word_(0), refresh_(false), use_gfx_opt_(false) {
    reset(false);
}

TMS9918A::~TMS9918A() = default;

void TMS9918A::reset(bool is_pal) {
    refresh_rate_per_sec_ = 0;
    clock_info_ = 0;
    memset(vram_, 0, sizeof(vram_));
    memset(cram_, 0, sizeof(cram_));
    memset(vdp_regs_, 0, sizeof(vdp_regs_));

    vdp_regs_[2] = 0xFF;
    vdp_regs_[3] = 0xFF;
    vdp_regs_[4] = 0x07;
    vdp_regs_[5] = 0xFF;
    vdp_regs_[0xA] = 0xFF;
    request_interrupt_ = false;
    control_word_ = 0;
    temp_word_ = 0;
    h_counter_ = 0;
    v_counter_ = 0;
    line_interrupt_ = 0xFF;
    v_scroll_ = 0;
    screen_disabled = true;
    is_pal_ = is_pal;
    v_counter_first_ = true;
    num_scanlines_ = is_pal_ ? NUM_PAL_VERTICAL : NUM_NTSC_VERTICAL;
    height_ = NUM_RES_VERTICAL;
    running_cycles_ = 0;
    reset_screen();
}

void TMS9918A::update(float next_cycle) {
    request_interrupt_ = test_bit(status_, 7) && is_reg_bit_set(1, 5);
    Word hcount = h_counter_;
    bool next_line = false;
    is_vblank_ = false;
    refresh_ = false;

    running_cycles_ += next_cycle;
    int clock_info = static_cast<int>(floorf(running_cycles_));
    clock_info_ += clock_info;
    int cycles = clock_info * 2;

    if ((hcount + cycles) > MACHINE_CLICKS_PER_SCANLINE)
        next_line = true;

    h_counter_ = (h_counter_ + cycles) % (MACHINE_CLICKS_PER_SCANLINE + 1);

    if (next_line) {
        Byte vcount = v_counter_;
        v_counter_++;

        if (vcount == 255) {
            refresh_rate_per_sec_++;
            v_counter_ = 0;
            v_counter_first_ = true;
            if (!use_gfx_opt_) render();
            refresh_ = true;
        } else if ((v_counter_ == v_jump()) && v_counter_first_) {
            v_counter_first_ = false;
            v_counter_ = v_jump_to();
        } else if (v_counter_ == height_) {
            if (use_gfx_opt_) render_opt();
            is_vblank_ = true;
            status_ = bit_set(status_, 7);
        }

        if (v_counter_ >= height_) {
            if (v_counter_ != height_)
                line_interrupt_ = vdp_regs_[0xA];
            v_scroll_ = vdp_regs_[9];
            Byte mode = vdp_mode();
            if (mode == 11) height_ = NUM_RES_VERT_MED;
            else if (mode == 14) height_ = NUM_RES_VERT_HIGH;
            else height_ = NUM_RES_VERTICAL;
        }

        if (v_counter_ < height_) {
            screen_disabled = !is_reg_bit_set(1, 6);
            if (!use_gfx_opt_) render();
        }

        if (v_counter_ <= height_) {
            bool underflow = false;
            if (line_interrupt_ == 0) underflow = true;
            line_interrupt_--;
            if (underflow) {
                line_interrupt_ = vdp_regs_[0xA];
                if (is_reg_bit_set(0, 4)) request_interrupt_ = true;
            }
        }
    }
    if (test_bit(status_, 7) && is_reg_bit_set(1, 5))
        request_interrupt_ = true;

    running_cycles_ -= clock_info;
}

Byte TMS9918A::read_vram(Byte addr) { return vram_[addr]; }
void TMS9918A::write_vram(Byte addr, Byte data) { vram_[addr] = data; }

Byte TMS9918A::get_status() {
    Byte res = status_;
    if (vdp_mode() == 2)
        status_ &= 0x2F;
    else
        status_ &= 0x1F;
    is_second_ctrl_write_ = false;
    request_interrupt_ = false;
    return res;
}

void TMS9918A::write_vdp_addr(Byte data) {
    if (is_second_ctrl_write_) {
        control_word_ &= 0xFF;
        control_word_ |= static_cast<Word>(data << 8);
        temp_word_ &= 0xFF;
        temp_word_ |= static_cast<Word>(data << 8);
        is_second_ctrl_write_ = false;

        switch (code_reg()) {
            case 0: read_buffer_ = vram_[address_reg()]; increment_addr(); break;
            case 1: break;
            case 2: set_reg_data(); break;
            case 3: break;
        }
    } else {
        temp_word_ &= 0xFF00;
        temp_word_ |= data;
        is_second_ctrl_write_ = true;
        control_word_ &= 0xFF00;
        control_word_ |= data;
    }
}

Byte TMS9918A::read_data_port() {
    is_second_ctrl_write_ = false;
    Byte res = read_buffer_;
    if (code_reg() == 0 || code_reg() == 1)
        read_buffer_ = vram_[address_reg()];
    increment_addr();
    return res;
}

void TMS9918A::write_data_port(Byte data) {
    is_second_ctrl_write_ = false;
    Byte code = code_reg();
    switch (code) {
        case 0: case 1: case 2: vram_[address_reg()] = data; break;
        case 3: cram_[address_reg() & 31] = data; break;
    }
    read_buffer_ = data;
    increment_addr();
}

void TMS9918A::increment_addr() {
    if (address_reg() == 0x3FFF)
        control_word_ &= 0xC000;
    else
        control_word_++;
}

Word TMS9918A::address_reg() const { return control_word_ & 0x3FFF; }
Byte TMS9918A::code_reg() const { return static_cast<Byte>(control_word_ >> 14); }

void TMS9918A::set_reg_data() {
    Byte data = static_cast<Byte>(control_word_ & 0xFF);
    Byte reg = static_cast<Byte>((control_word_ >> 8) & 0xF);
    if (reg > 11) return;
    vdp_regs_[reg] = data;
    if (reg == 5) {
        if (test_bit(status_, 7) && is_reg_bit_set(1, 5))
            request_interrupt_ = true;
    }
}

void TMS9918A::render_opt() {
    if (!frame_toggle) return;
    Byte backup = v_counter_;
    Byte mode = vdp_mode();
    for (int i = 0; i < static_cast<int>(height_); i++) {
        v_counter_ = static_cast<Byte>(i);
        if (mode == 2) { render_sprites_mode2(); render_bg_mode2(); }
        else { render_sprites_mode4(); render_bg_mode4(); }
    }
    v_counter_ = backup;
}

void TMS9918A::render() {
    if (!frame_toggle) return;
    Byte mode = vdp_mode();
    if (mode == 2) { render_sprites_mode2(); render_bg_mode2(); }
    else { render_sprites_mode4(); render_bg_mode4(); }
}

void TMS9918A::render_sprites_mode2() {
    Word sat = sat_base();
    Word sg = (vdp_regs_[6] & 7) << 11;
    int size = is_reg_bit_set(1, 1) ? 16 : 8;

    int sprite_cnt = 0;
    for (int s = 0; s < 32; s++) {
        Word loc = sat + s * 4;
        int y = vram_[loc];
        if (y == 0xD0) {
            if (!test_bit(status_, 6)) {
                status_ &= 0xE0;
                status_ |= static_cast<Byte>(s);
            }
            return;
        }
        if (y > 0xD0) y -= 0x100;
        y++;

        if ((v_counter_ >= y) && (v_counter_ < (y + size))) {
            Byte x = vram_[loc + 1];
            Byte pattern = vram_[loc + 2];
            Byte color = vram_[loc + 3];
            bool ec = test_bit(color, 7);
            if (ec) x -= 32;
            color &= 0xF;
            if (color == 0) continue;

            sprite_cnt++;
            if (sprite_cnt > 4) {
                set_mode2_illegal_sprites(static_cast<Byte>(s));
                return;
            }
            status_ = bit_reset(status_, 6);

            int line = v_counter_ - y;
            if (size == 8) {
                draw_mode2_sprite(sg + pattern * 8, x, static_cast<Byte>(line), color);
            } else {
                Word addr = sg + ((pattern & 252) * 8);
                draw_mode2_sprite(addr, x, static_cast<Byte>(line), color);
                draw_mode2_sprite(addr, static_cast<Byte>(x + 8), static_cast<Byte>(line + 16), color);
            }
        }
    }
    status_ &= 0xE0;
    status_ |= 31;
}

void TMS9918A::set_mode2_illegal_sprites(Byte sprite) {
    status_ = bit_set(status_, 6);
    status_ &= 0xE0;
    status_ |= sprite;
}

void TMS9918A::draw_mode2_sprite(Word addr, Byte x, Byte line, Byte color) {
    Byte r, g, b;
    get_old_style_color(color, r, g, b);
    Byte inv = 7;
    for (int i = 0; i < 8; i++, inv--) {
        Byte draw_line = vram_[addr + line];
        Byte xpos = x + i;
        if (pixel_color(xpos, v_counter_, 0) != SCREEN_BLANK_COLOR) {
            status_ = bit_set(status_, 5);
            continue;
        }
        if (!test_bit(draw_line, inv)) continue;
        write_to_screen(xpos, v_counter_, r, g, b);
    }
}

void TMS9918A::render_sprites_mode4() {
    int v = v_counter_;
    int sprite_cnt = 0;
    Word sat = sat_base();
    bool is_8x16 = false;
    int size = 8;
    bool shift_x = is_reg_bit_set(0, 3);
    bool use_second_pattern = is_reg_bit_set(6, 2);

    if (is_reg_bit_set(1, 1)) { is_8x16 = true; size = 16; }
    if (is_reg_bit_set(1, 0)) size = 16;

    for (int s = 0; s < 64; s++) {
        int y = vram_[sat + s];
        if ((height_ == NUM_RES_VERTICAL) && (y == 0xD0)) break;
        if (y > 0xD0) y -= 0x100;
        y++;

        if ((v >= y) && (v < (y + size))) {
            sprite_cnt++;
            int x = vram_[sat + 128 + s * 2];
            Word tile = vram_[sat + 129 + s * 2];

            if (sprite_cnt > 8) { set_sprite_overflow(); break; }
            if (shift_x) x -= 8;
            if (use_second_pattern) tile += 256;
            if (is_8x16) { if (y < (v + 9)) tile = bit_reset(tile, 0); }

            int start = tile * 32 + (4 * (v - y));
            Byte d1 = vram_[start], d2 = vram_[start + 1], d3 = vram_[start + 2], d4 = vram_[start + 3];

            for (int i = 0, col = 7; i < 8; i++, col--) {
                if ((x + i) >= NUM_RES_HORIZONTAL) continue;
                if (pixel_color(static_cast<Byte>(x + i), static_cast<Byte>(v), 0) != SCREEN_BLANK_COLOR) {
                    set_sprite_collision(); continue;
                }
                Byte pal = 0;
                pal = bit_get_val(d4, col) << 3;
                pal |= static_cast<Byte>(bit_get_val(d3, col) << 2);
                pal |= static_cast<Byte>(bit_get_val(d2, col) << 1);
                pal |= bit_get_val(d1, col);
                if (pal == 0) continue;

                Byte c = cram_[pal + 16];
                Byte r = c & 0x3; c >>= 2;
                Byte g = c & 0x3; c >>= 2;
                Byte b = c & 0x3;
                write_to_screen(static_cast<Byte>(x + i), static_cast<Byte>(v), color_shade(r), color_shade(g), color_shade(b));
            }
        }
    }
}

bool TMS9918A::is_reg_bit_set(int reg, Byte bit) { return test_bit(vdp_regs_[reg], bit); }
void TMS9918A::set_sprite_overflow() { status_ = bit_set(status_, 6); }
void TMS9918A::set_sprite_collision() { status_ = bit_set(status_, 5); }

void TMS9918A::render_bg_mode2() {
    Word name = name_base();
    Byte reg3 = vdp_regs_[3], reg4 = vdp_regs_[4];
    Word pg_base = test_bit(reg4, 2) ? 0x2000 : 0x0;
    Word col_base = test_bit(reg3, 7) ? 0x2000 : 0x0;
    Byte col_and = static_cast<Byte>((reg3 & 127) << 1);
    col_and = bit_set(col_and, 0);

    int row = v_counter_ / 8;
    int pg_table = 0;
    if (row > 7) {
        if (row > 15) { if (test_bit(reg4, 1)) pg_table = 2; }
        else { if (test_bit(reg4, 0)) pg_table = 1; }
    }
    Word pg_off = 0;
    if (pg_table == 1) pg_off = 256 * 8;
    else if (pg_table == 2) pg_off = 256 * 2 * 8;

    int line = v_counter_ % 8;

    for (int col = 0; col < 32; col++) {
        Word nc = name + ((row * 32) + col);
        Byte pattern = vram_[nc];
        Word pg_addr = pg_base + pattern * 8 + pg_off + line;
        Byte pixel_line = vram_[pg_addr];
        Byte col_idx = pattern & col_and;
        Byte color = vram_[col_base + col_idx * 8 + pg_off + line];
        Byte fore = static_cast<Byte>(color >> 4);
        Byte back = static_cast<Byte>(color & 0xF);

        int inv = 7;
        for (int x = 0; x < 8; x++, inv--) {
            Byte col_num = test_bit(pixel_line, inv) ? fore : back;
            if (col_num == 0) continue;
            Byte r, g, b;
            get_old_style_color(col_num, r, g, b);
            int xpos = col * 8 + x;
            if (pixel_color(static_cast<Byte>(xpos), static_cast<Byte>(v_counter_), 0) != SCREEN_BLANK_COLOR) continue;
            if (xpos >= NUM_RES_HORIZONTAL) continue;
            write_to_screen(static_cast<Byte>(xpos), v_counter_, r, g, b);
        }
    }
}

void TMS9918A::render_bg_mode4() {
    Word name = name_base();
    int v = v_counter_;
    Byte vs = v_scroll_, hs = vdp_regs_[8];

    int v_start_row = (vs >> 3), v_fine = (vs & 0x7);
    int h_start_col = (hs >> 3), h_fine = (hs & 0x7);
    bool limit_v = is_reg_bit_set(0, 7), limit_h = is_reg_bit_set(0, 6);
    bool mask_first = is_reg_bit_set(0, 5);
    int row = v / 8;

    for (int col = 0; col < 32; col++) {
        for (int x = 0; x < 8; x++) {
            int inv = 7 - x;
            bool allow_h = ((row > 1) || !limit_h);
            int xpos = (col * 8) + x;
            if (allow_h) {
                xpos = h_start_col * 8 + x + h_fine;
                xpos = xpos % static_cast<int>(width_);
            }
            bool allow_v = (((xpos / 8) > 23) && limit_v) ? false : true;
            int vrow = row;
            if (allow_v) {
                vrow += v_start_row;
                if (((v % 8) + v_fine) > 7) vrow++;
                int mod = (height_ == NUM_RES_VERTICAL) ? 28 : 32;
                vrow = vrow % mod;
            }

            Word nbo = name + vrow * 64 + col * 2;
            Word tile_data = (vram_[nbo + 1] << 8) | vram_[nbo];
            bool hi_pri = test_bit(tile_data, 12);
            bool use_spr_pal = test_bit(tile_data, 11);
            bool vf = test_bit(tile_data, 10), hf = test_bit(tile_data, 9);
            Word tile_def = tile_data & 0x1FF;

            int off = v;
            if (allow_v) off += vs;
            off = off % 8;
            if (vf) { off *= -1; off += 7; }

            tile_def *= 32;
            tile_def += 4 * off;

            Byte d1 = vram_[tile_def], d2 = vram_[tile_def+1], d3 = vram_[tile_def+2], d4 = vram_[tile_def+3];

            int cb = hf ? x : inv;
            Byte pal = 0;
            pal = bit_get_val(d4, cb) << 3;
            pal |= static_cast<Byte>(bit_get_val(d3, cb) << 2);
            pal |= static_cast<Byte>(bit_get_val(d2, cb) << 1);
            pal |= bit_get_val(d1, cb);

            bool masking = false;
            if ((xpos < 8) && mask_first) { masking = true; pal = vdp_regs_[7] & 15; use_spr_pal = true; }
            if (pal == 0) hi_pri = false;
            if (use_spr_pal) pal += 16;

            Byte c = cram_[pal];
            Byte r = c & 0x3; c >>= 2;
            Byte g = c & 0x3; c >>= 2;
            Byte b = c & 0x3;

            if (!masking && !hi_pri && (pixel_color(static_cast<Byte>(xpos), static_cast<Byte>(v), 0) != SCREEN_BLANK_COLOR)) continue;
            if (xpos >= NUM_RES_HORIZONTAL) continue;
            write_to_screen(static_cast<Byte>(xpos), static_cast<Byte>(v), color_shade(r), color_shade(g), color_shade(b));
        }
        h_start_col = (h_start_col + 1) % 32;
    }
}

void TMS9918A::reset_screen() {
    if (use_gfx_opt_) frame_toggle = !frame_toggle;
    else frame_toggle = true;

    if (height_ == NUM_RES_VERTICAL)
        memset(screen_standard, SCREEN_BLANK_COLOR, sizeof(screen_standard));
    else if (height_ == NUM_RES_VERT_MED)
        memset(screen_med, SCREEN_BLANK_COLOR, sizeof(screen_med));
    else
        memset(screen_high, SCREEN_BLANK_COLOR, sizeof(screen_high));
}

Word TMS9918A::sat_base() const {
    Byte reg5 = vdp_regs_[5];
    reg5 = bit_reset(reg5, 7);
    reg5 = bit_reset(reg5, 0);
    return static_cast<Word>(reg5 << 7);
}

Word TMS9918A::name_base() const {
    Byte reg2 = vdp_regs_[2];
    reg2 &= 0xF;
    reg2 = bit_reset(reg2, 0);

    if (height_ != NUM_RES_VERTICAL) {
        reg2 >>= 2;
        reg2 &= 0x3;
        switch (reg2) {
            case 0: return 0x700;
            case 1: return 0x1700;
            case 2: return 0x2700;
            case 3: return 0x3700;
        }
    }
    return static_cast<Word>(reg2 << 10);
}

Byte TMS9918A::color_shade(Byte val) const {
    switch (val) { case 0: return 0; case 1: return 85; case 2: return 170; case 3: return 255; default: return 0; }
}

Byte TMS9918A::vdp_mode() const {
    Byte res = 0;
    res |= static_cast<Byte>(bit_get_val(vdp_regs_[0], 2) << 3);
    res |= static_cast<Byte>(bit_get_val(vdp_regs_[1], 3) << 2);
    res |= static_cast<Byte>(bit_get_val(vdp_regs_[0], 1) << 1);
    res |= bit_get_val(vdp_regs_[1], 4);
    return res;
}

void TMS9918A::write_to_screen(Byte x, Byte y, Byte r, Byte g, Byte b) {
    if (height_ == NUM_RES_VERTICAL) { screen_standard[y][x][0]=r; screen_standard[y][x][1]=g; screen_standard[y][x][2]=b; }
    else if (height_ == NUM_RES_VERT_MED) { screen_med[y][x][0]=r; screen_med[y][x][1]=g; screen_med[y][x][2]=b; }
    else { screen_high[y][x][0]=r; screen_high[y][x][1]=g; screen_high[y][x][2]=b; }
}

Byte TMS9918A::pixel_color(Byte x, Byte y, int index) const {
    if (height_ == NUM_RES_VERTICAL) return screen_standard[y][x][index];
    if (height_ == NUM_RES_VERT_MED) return screen_med[y][x][index];
    return screen_high[y][x][index];
}

Byte TMS9918A::v_jump() const {
    if (is_pal_) {
        if (height_ == NUM_RES_VERTICAL) return 0xF2;
        if (height_ == NUM_RES_VERT_MED) return 0xFF;
        return 0xFF;
    }
    if (height_ == NUM_RES_VERTICAL) return 0xDA;
    if (height_ == NUM_RES_VERT_MED) return 0xEA;
    return 0xFF;
}

Byte TMS9918A::v_jump_to() const {
    if (is_pal_) {
        if (height_ == NUM_RES_VERTICAL) return 0xBA;
        if (height_ == NUM_RES_VERT_MED) return 0xC7;
        return 0xC1;
    }
    if (height_ == NUM_RES_VERTICAL) return 0xD5;
    if (height_ == NUM_RES_VERT_MED) return 0xE5;
    return 0xFF;
}

bool TMS9918A::get_refresh() {
    if (refresh_) { refresh_ = false; return true; }
    return false;
}

Byte TMS9918A::h_counter() const {
    Word mod = h_counter_ & 511;
    mod >>= 1;
    return static_cast<Byte>(mod & 0xFF);
}

void TMS9918A::dump_clock_info() {
    char buf[255];
    snprintf(buf, sizeof(buf), "Graphics Chip Clock Cycles Per Second: %lu  There has been %d frames", clock_info_, refresh_rate_per_sec_);
    Logger::instance()->log(buf, false);
    clock_info_ = 0;
    refresh_rate_per_sec_ = 0;
}
