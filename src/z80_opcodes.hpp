#pragma once

#include "z80.hpp"
#include "logger.hpp"
#include <cassert>
#include <cmath>

// ---- 8-bit load immediate ---- //

inline void Z80::cpu_load8_imm(Byte& reg) {
    ctx_.opcode_cycle = 7;
    Byte n = ctx_.read_memory(ctx_.PC);
    ctx_.PC++;
    reg = n;
}

inline void Z80::cpu_load8_reg(Byte& reg, Byte value) {
    ctx_.opcode_cycle = 4;
    reg = value;
}

inline void Z80::cpu_load8_mem(Byte& reg, Word addr) {
    ctx_.opcode_cycle = 7;
    reg = ctx_.read_memory(addr);
}

inline void Z80::cpu_load16(Word& reg) {
    ctx_.opcode_cycle = 10;
    Word n = read_word();
    ctx_.PC += 2;
    reg = n;
}

// ---- 8-bit arithmetic ---- //

inline void Z80::cpu_add8(Byte& reg, Byte to_add, int cycles, bool immediate, bool with_carry) {
    ctx_.opcode_cycle = cycles;
    Byte before = reg;
    unsigned int adding = 0;
    Byte non_mod = to_add;

    if (immediate) {
        Byte n = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
        adding = n;
        non_mod = n;
    } else {
        adding = to_add;
    }

    if (with_carry) {
        if (test_bit(ctx_.AF.lo, FLAG_C))
            adding++;
    }

    unsigned int result = reg + adding;
    reg = static_cast<Byte>(reg + adding);

    ctx_.AF.lo = 0;

    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (((non_mod ^ before ^ 0x80) & (non_mod ^ result) & 0x80))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    if ((before ^ result ^ non_mod) & 0x10)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    if ((before + adding) > 0xFF)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
}

inline void Z80::cpu_sub8(Byte& reg, Byte to_sub, int cycles, bool immediate, bool with_carry) {
    ctx_.opcode_cycle = cycles;
    Byte before = reg;
    unsigned int subtracting = 0;
    Byte non_mod = to_sub;

    if (immediate) {
        Byte n = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
        subtracting = n;
        non_mod = n;
    } else {
        subtracting = to_sub;
    }

    if (with_carry) {
        if (test_bit(ctx_.AF.lo, FLAG_C))
            subtracting++;
    }

    unsigned int result = reg - subtracting;
    reg = static_cast<Byte>(reg - subtracting);

    ctx_.AF.lo = 0;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if (before < subtracting)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if ((before ^ result ^ non_mod) & 0x10)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    if ((non_mod ^ before) & (before ^ result) & 0x80)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_and8(Byte& reg, Byte value, int cycles, bool immediate) {
    ctx_.opcode_cycle = cycles;
    Byte operand;
    if (immediate) {
        operand = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
    } else {
        operand = value;
    }

    reg &= operand;
    ctx_.AF.lo = 0;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);

    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_or8(Byte& reg, Byte value, int cycles, bool immediate) {
    ctx_.opcode_cycle = cycles;
    Byte operand;
    if (immediate) {
        operand = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
    } else {
        operand = value;
    }

    reg |= operand;
    ctx_.AF.lo = 0;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);

    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_xor8(Byte& reg, Byte value, int cycles, bool immediate) {
    ctx_.opcode_cycle = cycles;
    Byte operand;
    if (immediate) {
        operand = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
    } else {
        operand = value;
    }

    reg ^= operand;
    ctx_.AF.lo = 0;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);

    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_cp8(Byte reg, Byte to_sub, int cycles, bool immediate) {
    ctx_.opcode_cycle = cycles;
    Byte before = reg;
    Byte subtracting = 0;
    Byte non_mod = to_sub;

    if (immediate) {
        Byte n = ctx_.read_memory(ctx_.PC);
        ctx_.PC++;
        subtracting = n;
        non_mod = n;
    } else {
        subtracting = to_sub;
    }

    unsigned int result = reg - subtracting;
    reg = static_cast<Byte>(reg - subtracting);

    ctx_.AF.lo = 0;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if (before < subtracting)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if ((before ^ result ^ non_mod) & 0x10)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    if ((non_mod ^ before) & (before ^ result) & 0x80)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

// ---- 8-bit inc/dec ---- //

inline void Z80::cpu_inc8(Byte& reg, int cycles) {
    ctx_.opcode_cycle = cycles;
    Byte before = reg;
    reg++;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    if ((before & 0xF) == 0xF)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);

    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);

    if (before == 127)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_inc8_mem(Word addr, int cycles) {
    ctx_.opcode_cycle = cycles;
    Byte before = ctx_.read_memory(addr);
    ctx_.write_memory(addr, static_cast<Byte>(before + 1));
    Byte now = static_cast<Byte>(before + 1);

    if (now == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if ((before & 0xF) == 0xF)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    if (test_bit(now, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);

    if (before == 127)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_dec8(Byte& reg, int cycles) {
    ctx_.opcode_cycle = cycles;
    Byte before = reg;
    reg--;

    if (reg == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if ((before & 0x0F) == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);

    SignedByte vtest = static_cast<SignedByte>(before);
    if (vtest == -128)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);

    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if (test_bit(reg, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
}

inline void Z80::cpu_dec8_mem(Word addr, int cycles) {
    ctx_.opcode_cycle = cycles;
    Byte before = ctx_.read_memory(addr);
    ctx_.write_memory(addr, static_cast<Byte>(before - 1));
    Byte now = static_cast<Byte>(before - 1);

    if (now == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if ((before & 0x0F) == 0)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    if (test_bit(now, 7))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);

    SignedByte vtest = static_cast<SignedByte>(before);
    if (vtest == -128)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

// ---- 16-bit arithmetic ---- //

inline void Z80::cpu_add16(Word& reg, Word value, int cycles, bool with_carry) {
    ctx_.opcode_cycle = cycles;
    Word before = reg;
    unsigned int to_add = value;

    if (with_carry) {
        if (test_bit(ctx_.AF.lo, FLAG_C)) to_add++;
    }

    unsigned long result = static_cast<unsigned long>(before) + to_add;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    if (result & 0xFFFF0000)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);

    if (((before & 0x0FFF) + (to_add & 0x0FFF)) > 0x0FFF)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);

    reg = static_cast<Word>(result & 0xFFFF);

    if (with_carry) {
        if (!((before ^ to_add) & 0x8000) && ((before ^ reg) & 0x8000))
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
        else
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);

        if (reg == 0)
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
        else
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);

        if (test_bit(reg, 15))
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
        else
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    }
}

inline void Z80::cpu_sub16(Word& reg, Word value, int cycles, bool sub_carry) {
    ctx_.opcode_cycle = cycles;
    Word before = reg;
    int c = test_bit(ctx_.AF.lo, FLAG_C) ? 1 : 0;
    int res = reg - value - c;

    ctx_.AF.lo = 0;

    if (res & 0x10000)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (((before ^ res ^ value) >> 8) & 0x10)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if (!(res & 0xFFFF))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if ((value ^ before) & (before ^ res) & 0x8000)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);

    reg = static_cast<Word>(res & 0xFFFF);

    if (test_bit(reg, 15))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
}

inline void Z80::cpu_inc16(Word& reg, int cycles) {
    ctx_.opcode_cycle = cycles;
    reg++;
}

inline void Z80::cpu_dec16(Word& reg, int cycles) {
    ctx_.opcode_cycle = cycles;
    reg--;
}

// ---- Jumps / calls / returns ---- //

inline void Z80::cpu_jump(bool cond, int flag, bool expected) {
    ctx_.opcode_cycle = 10;
    if (!cond) {
        Word nn = read_word();
        ctx_.PC += 2;
        ctx_.PC = nn;
        return;
    }
    if (test_bit(ctx_.AF.lo, flag) == expected) {
        Word nn = read_word();
        ctx_.PC = nn;
    } else {
        ctx_.PC += 2;
    }
}

inline void Z80::cpu_jr(bool cond, int flag, bool expected) {
    ctx_.opcode_cycle = 12;
    if (!cond) {
        SignedByte n = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
        ctx_.PC += n;
    } else if (test_bit(ctx_.AF.lo, flag) == expected) {
        SignedByte n = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
        ctx_.PC += n;
    } else {
        ctx_.opcode_cycle = 7;
    }
    ctx_.PC++;
}

inline void Z80::cpu_call(bool cond, int flag, bool expected) {
    ctx_.opcode_cycle = 17;
    if (!cond) {
        Word nn = read_word();
        ctx_.PC += 2;
        push_stack(ctx_.PC);
        ctx_.PC = nn;
        return;
    }
    if (test_bit(ctx_.AF.lo, flag) == expected) {
        Word nn = read_word();
        ctx_.PC += 2;
        push_stack(ctx_.PC);
        ctx_.PC = nn;
    } else {
        ctx_.opcode_cycle = 10;
        ctx_.PC += 2;
    }
}

inline void Z80::cpu_ret(bool cond, int flag, bool expected) {
    ctx_.opcode_cycle = 11;
    if (!cond) {
        ctx_.PC = pop_stack();
        return;
    }
    if (test_bit(ctx_.AF.lo, flag) == expected) {
        ctx_.PC = pop_stack();
    } else {
        ctx_.opcode_cycle = 5;
    }
}

inline void Z80::cpu_rst(Byte n) {
    push_stack(ctx_.PC);
    ctx_.opcode_cycle = 11;
    ctx_.PC = n;
}

// ---- Rotates ---- //

inline void Z80::cpu_rlc(Byte& reg, bool is_a) {
    ctx_.opcode_cycle = is_a ? 4 : 8;
    bool msb = test_bit(reg, 7);
    reg <<= 1;

    if (msb) {
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
        reg = bit_set(reg, 0);
    } else {
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    }

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
        else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
        else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
        else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
}

inline void Z80::cpu_rlc_mem(Word addr, bool is_a) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool msb = test_bit(reg, 7);
    reg <<= 1;

    if (msb) { ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); reg = bit_set(reg, 0); }
    else { ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C); }

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_rrc(Byte& reg, bool is_a) {
    ctx_.opcode_cycle = is_a ? 4 : 8;
    bool lsb = test_bit(reg, 0);
    reg >>= 1;

    if (lsb) { ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); reg = bit_set(reg, 7); }
    else { ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C); }

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
}

inline void Z80::cpu_rrc_mem(Word addr, bool is_a) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool lsb = test_bit(reg, 0);
    reg >>= 1;

    if (lsb) { ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); reg = bit_set(reg, 7); }
    else { ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C); }

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_rl(Byte& reg, bool is_a) {
    ctx_.opcode_cycle = is_a ? 4 : 8;
    bool carry = test_bit(ctx_.AF.lo, FLAG_C);
    bool msb = test_bit(reg, 7);
    reg <<= 1;

    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    if (carry) reg = bit_set(reg, 0);

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
}

inline void Z80::cpu_rl_mem(Word addr, bool is_a) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool carry = test_bit(ctx_.AF.lo, FLAG_C);
    bool msb = test_bit(reg, 7);
    reg <<= 1;

    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    if (carry) reg = bit_set(reg, 0);

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_rr(Byte& reg, bool is_a) {
    ctx_.opcode_cycle = is_a ? 4 : 8;
    bool carry = test_bit(ctx_.AF.lo, FLAG_C);
    bool lsb = test_bit(reg, 0);
    reg >>= 1;

    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    if (carry) reg = bit_set(reg, 7);

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
}

inline void Z80::cpu_rr_mem(Word addr, bool is_a) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool carry = test_bit(ctx_.AF.lo, FLAG_C);
    bool lsb = test_bit(reg, 0);
    reg >>= 1;

    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    if (carry) reg = bit_set(reg, 7);

    if (!is_a) {
        if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
        int pc = bit_count(reg, 8);
        if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    ctx_.write_memory(addr, reg);
}

// ---- DAA ---- //

inline void Z80::cpu_daa() {
    Byte lo = ctx_.AF.hi & 0xF;
    bool c = test_bit(ctx_.AF.lo, FLAG_C);
    bool n = test_bit(ctx_.AF.lo, FLAG_N);
    bool h = test_bit(ctx_.AF.lo, FLAG_H);

    Word index = ctx_.AF.hi | (c ? 0x100 : 0) | (h ? 0x200 : 0) | (n ? 0x400 : 0);

    Word result = daa_table_[index];
    ctx_.AF.hi = static_cast<Byte>(result >> 8);
    ctx_.AF.lo = static_cast<Byte>(result & 0xFF);
    ctx_.opcode_cycle = 4;
}

// ---- Shifts ---- //

inline void Z80::cpu_sla(Byte& reg) {
    ctx_.opcode_cycle = 8;
    bool msb = test_bit(reg, 7);
    reg <<= 1;
    ctx_.AF.lo = 0;

    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_sla_mem(Word addr) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool msb = test_bit(reg, 7);
    reg <<= 1;
    ctx_.AF.lo = 0;

    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_sra(Byte& reg) {
    ctx_.opcode_cycle = 8;
    bool lsb = test_bit(reg, 0);
    bool msb = test_bit(reg, 7);
    ctx_.AF.lo = 0;
    reg >>= 1;

    if (msb) reg = bit_set(reg, 7);
    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_sra_mem(Word addr) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool lsb = test_bit(reg, 0);
    bool msb = test_bit(reg, 7);
    ctx_.AF.lo = 0;
    reg >>= 1;

    if (msb) reg = bit_set(reg, 7);
    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_srl(Byte& reg) {
    ctx_.opcode_cycle = 8;
    bool lsb = test_bit(reg, 0);
    ctx_.AF.lo = 0;
    reg >>= 1;

    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_srl_mem(Word addr) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool lsb = test_bit(reg, 0);
    ctx_.AF.lo = 0;
    reg >>= 1;

    if (lsb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    ctx_.write_memory(addr, reg);
}

inline void Z80::cpu_sll(Byte& reg) {
    ctx_.opcode_cycle = 8;
    bool msb = test_bit(reg, 7);
    ctx_.AF.lo = 0;
    reg <<= 1;

    reg = bit_set(reg, 0);
    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_sll_mem(Word addr) {
    ctx_.opcode_cycle = 15;
    Byte reg = ctx_.read_memory(addr);
    bool msb = test_bit(reg, 7);
    ctx_.AF.lo = 0;
    reg <<= 1;

    reg = bit_set(reg, 0);
    if (msb) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if (reg == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    if (test_bit(reg, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(reg, 8);
    if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    ctx_.write_memory(addr, reg);
}

// ---- Bit operations ---- //

inline void Z80::cpu_bit(Byte reg, int bit, int cycles) {
    bool is_set = test_bit(reg, bit);
    if (is_set) {
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    } else {
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    }
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);

    if ((bit == 7) && is_set)
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);

    ctx_.opcode_cycle = cycles;
}

inline void Z80::cpu_set(Byte& reg, int bit) {
    reg = bit_set(reg, bit);
    ctx_.opcode_cycle = 8;
}

inline void Z80::cpu_set_mem(Word addr, int bit) {
    Byte mem = ctx_.read_memory(addr);
    mem = bit_set(mem, bit);
    ctx_.write_memory(addr, mem);
    ctx_.opcode_cycle = 15;
}

inline void Z80::cpu_res(Byte& reg, int bit) {
    reg = bit_reset(reg, bit);
    ctx_.opcode_cycle = 8;
}

inline void Z80::cpu_res_mem(Word addr, int bit) {
    Byte mem = ctx_.read_memory(addr);
    mem = bit_reset(mem, bit);
    ctx_.write_memory(addr, mem);
    ctx_.opcode_cycle = 15;
}

// ---- IO ---- //

inline void Z80::cpu_in(Byte& data) {
    ctx_.opcode_cycle = 12;
    data = ctx_.read_io(ctx_.BC.lo);

    if (test_bit(data, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (data == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);

    int pc = bit_count(data, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_out(Byte addr, Byte data) {
    ctx_.opcode_cycle = 12;
    ctx_.write_io(addr, data);
}

inline void Z80::cpu_in_imm(Byte& data) {
    ctx_.opcode_cycle = 11;
    Byte n = ctx_.read_memory(ctx_.PC);
    ctx_.PC++;
    data = ctx_.read_io(n);
}

inline void Z80::cpu_out_imm(Byte data) {
    ctx_.opcode_cycle = 11;
    Byte n = ctx_.read_memory(ctx_.PC);
    ctx_.PC++;
    ctx_.write_io(n, data);
}

// ---- Block IO ---- //

inline void Z80::cpu_outi() {
    ctx_.opcode_cycle = 16;
    ctx_.write_io(ctx_.BC.lo, ctx_.read_memory(ctx_.HL.reg));
    ctx_.HL.reg++;
    ctx_.BC.hi--;

    Byte n = static_cast<Byte>(ctx_.BC.hi + ctx_.read_memory(ctx_.HL.reg));
    if (test_bit(n, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    int pc = bit_count(n, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_otir() {
    cpu_outi();
    if (ctx_.BC.hi != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline void Z80::cpu_outd() {
    ctx_.opcode_cycle = 16;
    ctx_.write_io(ctx_.BC.lo, ctx_.read_memory(ctx_.HL.reg));
    ctx_.HL.reg--;
    ctx_.BC.hi--;

    Byte n = static_cast<Byte>(ctx_.BC.hi + ctx_.read_memory(ctx_.HL.reg));
    if (test_bit(n, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    int pc = bit_count(n, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_otdr() {
    cpu_outd();
    if (ctx_.BC.hi != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline Byte Z80::cpu_cpi() {
    ctx_.opcode_cycle = 16;
    Byte val = ctx_.read_memory(ctx_.HL.reg);
    Byte before = ctx_.AF.hi;
    Byte result = static_cast<Byte>(before - val);
    ctx_.HL.reg++;
    ctx_.BC.hi--;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (result == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if ((before ^ val ^ result) & 0x10) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    if (test_bit(result, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    return result;
}

inline void Z80::cpu_cpir() {
    Byte result = cpu_cpi();
    if (ctx_.BC.hi != 0 && result != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline Byte Z80::cpu_cpd() {
    ctx_.opcode_cycle = 16;
    Byte val = ctx_.read_memory(ctx_.HL.reg);
    Byte before = ctx_.AF.hi;
    Byte result = static_cast<Byte>(before - val);
    ctx_.HL.reg--;
    ctx_.BC.hi--;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (result == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if ((before ^ val ^ result) & 0x10) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    if (test_bit(result, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    return result;
}

inline void Z80::cpu_cpdr() {
    Byte result = cpu_cpd();
    if (ctx_.BC.hi != 0 && result != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline void Z80::cpu_ini() {
    ctx_.opcode_cycle = 16;
    Byte val = ctx_.read_io(ctx_.BC.lo);
    ctx_.write_memory(ctx_.HL.reg, val);
    ctx_.HL.reg++;
    ctx_.BC.hi--;

    Byte n = static_cast<Byte>(ctx_.BC.hi + val);
    if (test_bit(n, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    int pc = bit_count(n, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_inir() {
    cpu_ini();
    if (ctx_.BC.hi != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline void Z80::cpu_ind() {
    ctx_.opcode_cycle = 16;
    Byte val = ctx_.read_io(ctx_.BC.lo);
    ctx_.write_memory(ctx_.HL.reg, val);
    ctx_.HL.reg--;
    ctx_.BC.hi--;

    Byte n = static_cast<Byte>(ctx_.BC.hi + val);
    if (test_bit(n, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    if (ctx_.BC.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
    int pc = bit_count(n, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_indr() {
    cpu_ind();
    if (ctx_.BC.hi != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

// ---- Block transfer ---- //

inline void Z80::cpu_ldi() {
    ctx_.opcode_cycle = 16;
    ctx_.write_memory(ctx_.DE.reg, ctx_.read_memory(ctx_.HL.reg));
    ctx_.DE.reg++;
    ctx_.HL.reg++;
    ctx_.BC.reg--;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.BC.reg != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_ldir() {
    cpu_ldi();
    if (ctx_.BC.reg != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline void Z80::cpu_ldd() {
    ctx_.opcode_cycle = 16;
    ctx_.write_memory(ctx_.DE.reg, ctx_.read_memory(ctx_.HL.reg));
    ctx_.DE.reg--;
    ctx_.HL.reg--;
    ctx_.BC.reg--;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.BC.reg != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_lddr() {
    cpu_ldd();
    if (ctx_.BC.reg != 0) {
        ctx_.opcode_cycle = 21;
        ctx_.PC -= 2;
    }
}

inline void Z80::cpu_djnz() {
    ctx_.BC.hi--;
    if (ctx_.BC.hi != 0) {
        ctx_.opcode_cycle = 13;
        SignedByte n = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
        ctx_.PC += n;
    } else {
        ctx_.opcode_cycle = 8;
    }
    ctx_.PC++;
}

// ---- Misc ---- //

inline void Z80::cpu_exchange(Word& reg1, Word& reg2) {
    ctx_.opcode_cycle = 4;
    Word temp = reg1;
    reg1 = reg2;
    reg2 = temp;
}

inline void Z80::cpu_load_nnn(Word reg) {
    ctx_.opcode_cycle = 16;
    Word nn = read_word();
    ctx_.PC += 2;
    ctx_.write_memory(nn, static_cast<Byte>(reg & 0xFF));
    ctx_.write_memory(static_cast<Word>(nn + 1), static_cast<Byte>(reg >> 8));
}

inline void Z80::cpu_load_reg_nnn(Word& reg) {
    ctx_.opcode_cycle = 16;
    Word nn = read_word();
    ctx_.PC += 2;
    Byte lo = ctx_.read_memory(nn);
    Byte hi = ctx_.read_memory(static_cast<Word>(nn + 1));
    reg = static_cast<Word>((hi << 8) | lo);
}

inline void Z80::cpu_ld_a_i() {
    ctx_.AF.hi = ctx_.I;
    ctx_.opcode_cycle = 9;
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.IFF2) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
}

inline void Z80::cpu_ld_a_r() {
    ctx_.AF.hi = ctx_.R;
    ctx_.opcode_cycle = 9;
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.IFF2) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
    if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
}

inline void Z80::cpu_neg() {
    Byte before = ctx_.AF.hi;
    ctx_.AF.hi = static_cast<Byte>(0 - before);
    ctx_.opcode_cycle = 8;

    ctx_.AF.lo = 0;
    if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
    if (before != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
    if ((before & 0x0F) != 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
    if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    if (before == 0x80) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_rld() {
    Byte hl_val = ctx_.read_memory(ctx_.HL.reg);
    Byte a_val = ctx_.AF.hi;
    ctx_.AF.hi = static_cast<Byte>((a_val & 0xF0) | (hl_val >> 4));
    hl_val = static_cast<Byte>((hl_val << 4) | (a_val & 0x0F));
    ctx_.write_memory(ctx_.HL.reg, hl_val);
    ctx_.opcode_cycle = 18;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(ctx_.AF.hi, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

inline void Z80::cpu_rrd() {
    Byte hl_val = ctx_.read_memory(ctx_.HL.reg);
    Byte a_val = ctx_.AF.hi;
    ctx_.AF.hi = static_cast<Byte>((a_val & 0xF0) | (hl_val & 0x0F));
    hl_val = static_cast<Byte>((hl_val >> 4) | ((a_val & 0x0F) << 4));
    ctx_.write_memory(ctx_.HL.reg, hl_val);
    ctx_.opcode_cycle = 18;

    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
    ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
    if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
    if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S);
    else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
    int pc = bit_count(ctx_.AF.hi, 8);
    if ((pc == 0) || ((pc % 2) == 0))
        ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV);
    else
        ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
}

// ---- IX/IY helpers ---- //

inline void Z80::cpu_load8_ixiy(Byte& store, const Z80Register& reg) {
    ctx_.opcode_cycle = 19;
    SignedByte disp = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
    ctx_.PC++;
    Word addr = static_cast<Word>(reg.reg + disp);
    store = ctx_.read_memory(addr);
}

inline void Z80::cpu_load8_mem_ixiy(Byte value, const Z80Register& reg) {
    ctx_.opcode_cycle = 19;
    SignedByte disp = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
    ctx_.PC++;
    Word addr = static_cast<Word>(reg.reg + disp);
    ctx_.write_memory(addr, value);
}

// ---- DDFD rotate helpers ---- //

inline void Z80::cpu_ddfd_rlc(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_rlc(val, false);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_rrc(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_rrc(val, false);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_rl(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_rl(val, false);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_rr(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_rr(val, false);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_sla(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_sla(val);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_sra(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_sra(val);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_srl(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_srl(val);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_sll(Byte& reg, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_sll(val);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_bit(Byte& reg, int bit, Word& ixiy, SignedByte& disp) {
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    cpu_bit(val, bit, 20);
    reg = val;
}

inline void Z80::cpu_ddfd_set(Byte& reg, int bit, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    val = bit_set(val, bit);
    reg = val;
    ctx_.write_memory(addr, val);
}

inline void Z80::cpu_ddfd_res(Byte& reg, int bit, Word& ixiy, SignedByte& disp) {
    ctx_.opcode_cycle = 23;
    Word addr = static_cast<Word>(ixiy + disp);
    Byte val = ctx_.read_memory(addr);
    val = bit_reset(val, bit);
    reg = val;
    ctx_.write_memory(addr, val);
}
