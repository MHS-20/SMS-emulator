#include "z80.hpp"
#include "z80_mnemonics.hpp"
#include "z80_opcodes.hpp"
#include "z80_jump_table.hpp"
#include "z80_ddfd.hpp"
#include "logger.hpp"
#include <cstdio>
#include <cstring>
#include <cassert>
#include <cmath>

Z80::Z80() {
    memset(daa_table_, 0, sizeof(daa_table_));
    memset(zsp_table_, 0, sizeof(zsp_table_));
    init_daa_table();
}

Z80::~Z80() = default;

Word Z80::get_ixiy_addr(Word base) {
    SignedByte offset = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
    ctx_.PC++;
    return static_cast<Word>(base + offset);
}

Word Z80::read_word() {
    Word result = ctx_.read_memory(ctx_.PC + 1);
    result = static_cast<Word>(result << 8);
    result |= ctx_.read_memory(ctx_.PC);
    return result;
}

void Z80::push_stack(Word word) {
    Byte hi = static_cast<Byte>(word >> 8);
    Byte lo = static_cast<Byte>(word & 0xFF);
    ctx_.SP.reg--;
    ctx_.write_memory(ctx_.SP.reg, hi);
    ctx_.SP.reg--;
    ctx_.write_memory(ctx_.SP.reg, lo);
}

Word Z80::pop_stack() {
    Word word = static_cast<Word>(ctx_.read_memory(ctx_.SP.reg + 1) << 8);
    word |= ctx_.read_memory(ctx_.SP.reg);
    ctx_.SP.reg += 2;
    return word;
}

void Z80::increment_R() {
    if ((ctx_.R & 127) == 127)
        ctx_.R = ctx_.R & 128;
    else
        ctx_.R++;
}

int Z80::execute_next_opcode() {
    ctx_.opcode_cycle = 0;
    Byte opcode = ctx_.read_memory(ctx_.PC);

    log_inst(opcode, "", false);

    ctx_.PC_start = ctx_.PC;
    ctx_.PC++;
    increment_R();

    execute_opcode(opcode);

    if ((opcode != 0xFB) && ctx_.EI_pending) {
        ctx_.EI_pending = false;
        ctx_.IFF1 = true;
        ctx_.IFF2 = true;
    }

    if (ctx_.opcode_cycle == 0) {
        char buf[255];
        snprintf(buf, sizeof(buf), "Opcode %02x didn't add to opcode_cycle", opcode);
        Logger::instance()->log(buf, true);
        assert(false);
    }

    return ctx_.opcode_cycle;
}

void Z80::log_inst(Byte opcode, const char* subset, bool show_mnemonic) {
    if (false) {
        char buf[255];
        snprintf(buf, sizeof(buf), "%s%02x %s. PC: %04x. AF: %04x. BC: %04x. DE: %04x. HL: %04x.",
                 subset, opcode, show_mnemonic ? Z80MNEMONICS_STANDARD[opcode] : "",
                 ctx_.PC, ctx_.AF.reg, ctx_.BC.reg, ctx_.DE.reg, ctx_.HL.reg);
        Logger::instance()->log(buf, false);
    }
}

void Z80::init_daa_table() {
    for (int i = 0; i < 256; ++i) {
        Byte zf = (i == 0) ? 0x40 : 0;
        Byte sf = static_cast<Byte>(i & 0x80);
        Byte vf = 0x04;
        for (int v = 128; v != 0; v >>= 1) {
            if (i & v) vf ^= 0x04;
        }
        zsp_table_[i] = static_cast<Byte>(zf | sf | vf);
    }

    for (int x = 0; x < 0x800; ++x) {
        bool nf = (x & 0x400) != 0;
        bool hf = (x & 0x200) != 0;
        bool cf = (x & 0x100) != 0;
        Byte a = static_cast<Byte>(x & 0xFF);
        Byte hi = static_cast<Byte>(a / 16);
        Byte lo = static_cast<Byte>(a & 15);
        Byte diff;

        if (cf) {
            diff = ((lo <= 9) && !hf) ? 0x60 : 0x66;
        } else {
            if (lo >= 10) {
                diff = (hi <= 8) ? 0x06 : 0x66;
            } else {
                if (hi >= 10) {
                    diff = hf ? 0x66 : 0x60;
                } else {
                    diff = hf ? 0x06 : 0x00;
                }
            }
        }

        Byte res_a = static_cast<Byte>(nf ? a - diff : a + diff);
        Byte res_f = static_cast<Byte>(zsp_table_[res_a] | (nf ? 0x02 : 0));

        if (cf || ((lo <= 9) ? (hi >= 10) : (hi >= 9)))
            res_f |= 0x01;
        if (nf ? (hf && (lo <= 5)) : (lo >= 10))
            res_f |= 0x10;

        daa_table_[x] = static_cast<Word>((res_a << 8) + res_f);
    }
}
