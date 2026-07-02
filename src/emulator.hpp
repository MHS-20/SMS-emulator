#pragma once

#include "types.hpp"
#include "z80.hpp"
#include "tms9918a.hpp"
#include "sn79489.hpp"

class Emulator {
public:
    Emulator();
    ~Emulator();

    void reset();
    void insert_cartridge(const char* path);
    void update();

    Byte read_memory(Word address);
    void write_memory(Word address, Byte data);
    Byte read_io(Byte address);
    void write_io(Byte address, Byte data);

    TMS9918A& graphics() { return graphics_; }
    Z80& cpu() { return z80_; }

    void set_key_pressed(int player, int key);
    void set_key_released(int player, int key);
    void reset_button();
    void dump_clock_info();
    void set_gfx_opt(bool use) { graphics_.set_gfx_opt(use); }
    void check_interrupts();

    static const long long MACHINE_CLICKS = 10738635;
    static const int CPU_CYCLES_TO_MACHINE_CLICKS = 3;

private:
    bool is_pal() const;
    bool is_code_masters();
    void do_mem_page(Word address, Byte data);
    void do_mem_page_cm(Word address, Byte data);

    unsigned long cycles_this_update_{0};
    int fps_{60};
    TMS9918A graphics_;
    SN79489 sound_;
    Z80 z80_;
    Byte ram_bank_[2][0x4000]{};
    Byte keyboard_port1_{0xFF};
    Byte keyboard_port2_{0xFF};
    bool is_pal_{false};
    bool is_code_masters_{false};
    bool one_meg_cart_{false};
    unsigned long clock_info_{0};
    Byte first_bank_page_{0};
    Byte second_bank_page_{1};
    Byte third_bank_page_{2};
    int current_ram_{-1};
};
