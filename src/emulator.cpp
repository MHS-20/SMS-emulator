#include "emulator.hpp"
#include "logger.hpp"
#include <cstdio>
#include <cstring>
#include <cassert>

Emulator::Emulator() : fps_(60), is_pal_(false), is_code_masters_(false) {
    reset();
}

Emulator::~Emulator() = default;

void Emulator::reset() {
    clock_info_ = 0;
    Z80Context* ctx = z80_.context();
    memset(ctx->cartridge_rom, 0, sizeof(ctx->cartridge_rom));
    memset(ctx->internal_ram, 0, sizeof(ctx->internal_ram));
    memset(ram_bank_, 0, sizeof(ram_bank_));

    ctx->AF.reg = 0;
    ctx->BC.reg = 0;
    ctx->DE.reg = 0;
    ctx->HL.reg = 0;
    ctx->AF_prime.reg = 0;
    ctx->BC_prime.reg = 0;
    ctx->DE_prime.reg = 0;
    ctx->HL_prime.reg = 0;
    ctx->IX.reg = 0;
    ctx->IY.reg = 0;
    ctx->I = 0;
    ctx->R = 0;
    ctx->PC = 0;
    ctx->opcode_cycle = 0;
    ctx->SP.reg = 0xDFF0;
    ctx->internal_ram[0xFFFF] = 2;
    ctx->internal_ram[0xFFFE] = 1;

    ctx->read_memory = [this](Word addr) { return read_memory(addr); };
    ctx->write_memory = [this](Word addr, Byte data) { write_memory(addr, data); };
    ctx->read_io = [this](Byte addr) { return read_io(addr); };
    ctx->write_io = [this](Byte addr, Byte data) { write_io(addr, data); };

    ctx->IFF1 = false; ctx->IFF2 = false;
    ctx->halted = false;
    ctx->interrupt_mode = 1;
    ctx->NMI = false; ctx->NMI_servicing = false;
    ctx->EI_pending = false;

    keyboard_port1_ = 0xFF;
    keyboard_port2_ = 0xFF;
    cycles_this_update_ = 0;
    one_meg_cart_ = false;
    current_ram_ = -1;
    sound_.reset();
}

void Emulator::insert_cartridge(const char* path) {
    Z80Context* ctx = z80_.context();
    FILE* in = fopen(path, "rb");
    if (!in) {
        Logger::instance()->log("Failed to open ROM file", true);
        return;
    }
    fseek(in, 0L, SEEK_END);
    long end_pos = ftell(in);
    long size = end_pos;
    fclose(in);

    in = fopen(path, "rb");
    end_pos = end_pos % 16384;
    if ((end_pos == 512) || (end_pos == 64)) {
        char header[1000];
        if (end_pos == 512) fread(header, 1, 512, in);
        else fread(header, 1, 64, in);
        size -= end_pos;
    }

    fread(ctx->cartridge_rom, 1, sizeof(ctx->cartridge_rom), in);
    fclose(in);

    one_meg_cart_ = (size > 0x80000);
    memcpy(&ctx->internal_ram[0x0], &ctx->cartridge_rom[0x0], 0xC000);
    ctx->internal_ram[0xFFFE] = 0x01;
    ctx->internal_ram[0xFFFF] = 0x02;

    first_bank_page_ = 0;
    second_bank_page_ = 1;
    third_bank_page_ = 2;

    is_pal_ = false;
    graphics_.reset(is_pal_);
    fps_ = is_pal_ ? 50 : 60;
    is_code_masters_ = is_code_masters();

    if (is_code_masters_) {
        do_mem_page_cm(0x0, 0);
        do_mem_page_cm(0x4000, 1);
        do_mem_page_cm(0x8000, 0);
    }
}

void Emulator::update() {
    Z80Context* ctx = z80_.context();
    unsigned long target_cpu = MACHINE_CLICKS / fps_;

    cycles_this_update_ = 0;
    graphics_.reset_screen();

    while (!graphics_.get_refresh()) {
        int cycles;
        if (ctx->halted) cycles = 4;
        else cycles = z80_.execute_next_opcode();

        check_interrupts();
        cycles *= 2;
        cycles_this_update_ += cycles;
        clock_info_ += cycles;

        float vdp_clk = static_cast<float>(cycles) / 2.0f;
        graphics_.update(vdp_clk);

        float sound_cycles = static_cast<float>(cycles) / CPU_CYCLES_TO_MACHINE_CLICKS;
        sound_.update(sound_cycles);
    }
}

void Emulator::check_interrupts() {
    Z80Context* ctx = z80_.context();
    if (ctx->NMI && !ctx->NMI_servicing) {
        z80_.increment_R();
        ctx->NMI_servicing = true;
        ctx->NMI = false;
        ctx->IFF1 = false;
        ctx->halted = false;
        z80_.push_stack(ctx->PC);
        ctx->PC = 0x66;
    }
    if (graphics_.is_requesting_interrupt()) {
        z80_.increment_R();
        if (ctx->IFF1 && ctx->interrupt_mode == 1) {
            ctx->halted = false;
            z80_.push_stack(ctx->PC);
            ctx->PC = 0x38;
            ctx->IFF1 = false;
            ctx->IFF2 = false;
        }
    }
}

Byte Emulator::read_memory(Word address) {
    Z80Context* ctx = z80_.context();
    Word addr = address;
    if (addr >= 0xFFFC) addr -= 0x2000;

    if (!is_code_masters_ && (addr < 0x400))
        return ctx->internal_ram[addr];
    else if (addr < 0x4000)
        return ctx->cartridge_rom[addr + (0x4000 * first_bank_page_)];
    else if (addr < 0x8000)
        return ctx->cartridge_rom[(addr - 0x4000) + (0x4000 * second_bank_page_)];
    else if (addr < 0xC000) {
        if (current_ram_ > -1)
            return ram_bank_[current_ram_][addr - 0x8000];
        else
            return ctx->cartridge_rom[(addr - 0x8000) + (0x4000 * third_bank_page_)];
    }
    return ctx->internal_ram[addr];
}

void Emulator::write_memory(Word address, Byte data) {
    Z80Context* ctx = z80_.context();

    if (is_code_masters_) {
        if (address == 0x0) do_mem_page_cm(address, data);
        else if (address == 0x4000) do_mem_page_cm(address, data);
        else if (address == 0x8000) do_mem_page_cm(address, data);
    }
    if (address < 0x8000) return;
    else if (address < 0xC000) {
        if (current_ram_ > -1) { ram_bank_[current_ram_][address - 0x8000] = data; return; }
        else return;
    }

    ctx->internal_ram[address] = data;
    if (address >= 0xFFFC) {
        if (!is_code_masters_) do_mem_page(address, data);
    }
    if (address >= 0xC000 && address < 0xDFFC) ctx->internal_ram[address + 0x2000] = data;
    if (address >= 0xE000) ctx->internal_ram[address - 0x2000] = data;
}

void Emulator::do_mem_page_cm(Word address, Byte data) {
    Byte page = data;
    page = bit_reset(page, 7);
    page = bit_reset(page, 6);
    page = bit_reset(page, 5);
    switch (address) {
        case 0x0: first_bank_page_ = page; break;
        case 0x4000: second_bank_page_ = page; break;
        case 0x8000: third_bank_page_ = page; break;
    }
}

void Emulator::do_mem_page(Word address, Byte data) {
    Z80Context* ctx = z80_.context();
    if (address >= 0xFFFC) {
        Byte page = one_meg_cart_ ? static_cast<Byte>(data & 0x3F) : static_cast<Byte>(data & 0x1F);
        ctx->internal_ram[address - 0x2000] = data;

        switch (address) {
            case 0xFFFC:
                if (test_bit(data, 3)) {
                    current_ram_ = test_bit(data, 2) ? 1 : 0;
                } else {
                    current_ram_ = -1;
                }
                assert(!test_bit(data, 4));
                break;
            case 0xFFFD: first_bank_page_ = page; break;
            case 0xFFFE: second_bank_page_ = page; break;
            case 0xFFFF:
                if (!test_bit(ctx->internal_ram[0xFFFC], 3))
                    third_bank_page_ = page;
                break;
        }
    }
}

Byte Emulator::read_io(Byte address) {
    if (address < 0x40) return 0xFF;
    if ((address >= 0x40) && (address <= 0x7F)) {
        if ((address % 2) == 0) return graphics_.v_counter();
        return 0;
    }
    if ((address >= 0x80) && (address <= 0xBF)) {
        if ((address % 2) == 0) return graphics_.read_data_port();
        return graphics_.get_status();
    }
    switch (address) {
        case 0xBE: return graphics_.read_data_port();
        case 0xBF: return graphics_.get_status();
        case 0xBD: return graphics_.get_status();
        case 0x7F: return graphics_.h_counter();
        case 0x7E: return graphics_.v_counter();
        case 0xDC: case 0xC0: case 0x66: return keyboard_port1_;
        case 0xDD: case 0xC1: return keyboard_port2_;
        default: return 0xFF;
    }
}

void Emulator::write_io(Byte address, Byte data) {
    if (address < 0x40) return;
    if ((address >= 0x40) && (address < 0x80)) {
        sound_.write_data(cycles_this_update_, data);
        return;
    }
    switch (address) {
        case 0xBE: graphics_.write_data_port(data); break;
        case 0xBF: case 0xBD: graphics_.write_vdp_addr(data); break;
    }
}

bool Emulator::is_pal() const { return is_pal_; }

void Emulator::set_key_pressed(int player, int key) {
    Byte& port = (player == 1) ? keyboard_port1_ : keyboard_port2_;
    port = bit_reset(port, key);
}

void Emulator::set_key_released(int player, int key) {
    Byte& port = (player == 1) ? keyboard_port1_ : keyboard_port2_;
    port = bit_set(port, key);
}

bool Emulator::is_code_masters() {
    Z80Context* ctx = z80_.context();
    Word checksum = static_cast<Word>(ctx->internal_ram[0x7fe7] << 8);
    checksum |= ctx->internal_ram[0x7fe6];
    if (checksum == 0) return false;

    Word compute = static_cast<Word>(0x10000 - checksum);
    Word answer = static_cast<Word>(ctx->internal_ram[0x7fe9] << 8);
    answer |= ctx->internal_ram[0x7fe8];
    return compute == answer;
}

void Emulator::reset_button() {
    Z80Context* ctx = z80_.context();
    if (!ctx->NMI_servicing) ctx->NMI = true;
    set_key_pressed(2, 4);
}

void Emulator::dump_clock_info() {
    graphics_.dump_clock_info();
    sound_.dump_clock_info();
    clock_info_ = 0;
}
