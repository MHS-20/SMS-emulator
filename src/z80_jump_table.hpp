#pragma once

#include "z80.hpp"
#include "z80_opcodes.hpp"
#include "logger.hpp"
#include <cassert>
#include <cstdio>

inline void Z80::execute_opcode(Byte opcode) {
    switch (opcode) {
        case 0x00: ctx_.opcode_cycle = 4; break;
        case 0x06: cpu_load8_imm(ctx_.BC.hi); break;
        case 0x0E: cpu_load8_imm(ctx_.BC.lo); break;
        case 0x16: cpu_load8_imm(ctx_.DE.hi); break;
        case 0x1E: cpu_load8_imm(ctx_.DE.lo); break;
        case 0x26: cpu_load8_imm(ctx_.HL.hi); break;
        case 0x2E: cpu_load8_imm(ctx_.HL.lo); break;
        case 0x3E: cpu_load8_imm(ctx_.AF.hi); break;

        case 0x7F: cpu_load8_reg(ctx_.AF.hi, ctx_.AF.hi); break;
        case 0x78: cpu_load8_reg(ctx_.AF.hi, ctx_.BC.hi); break;
        case 0x79: cpu_load8_reg(ctx_.AF.hi, ctx_.BC.lo); break;
        case 0x7A: cpu_load8_reg(ctx_.AF.hi, ctx_.DE.hi); break;
        case 0x7B: cpu_load8_reg(ctx_.AF.hi, ctx_.DE.lo); break;
        case 0x7C: cpu_load8_reg(ctx_.AF.hi, ctx_.HL.hi); break;
        case 0x7D: cpu_load8_reg(ctx_.AF.hi, ctx_.HL.lo); break;
        case 0x40: cpu_load8_reg(ctx_.BC.hi, ctx_.BC.hi); break;
        case 0x41: cpu_load8_reg(ctx_.BC.hi, ctx_.BC.lo); break;
        case 0x42: cpu_load8_reg(ctx_.BC.hi, ctx_.DE.hi); break;
        case 0x43: cpu_load8_reg(ctx_.BC.hi, ctx_.DE.lo); break;
        case 0x44: cpu_load8_reg(ctx_.BC.hi, ctx_.HL.hi); break;
        case 0x45: cpu_load8_reg(ctx_.BC.hi, ctx_.HL.lo); break;
        case 0x48: cpu_load8_reg(ctx_.BC.lo, ctx_.BC.hi); break;
        case 0x49: cpu_load8_reg(ctx_.BC.lo, ctx_.BC.lo); break;
        case 0x4A: cpu_load8_reg(ctx_.BC.lo, ctx_.DE.hi); break;
        case 0x4B: cpu_load8_reg(ctx_.BC.lo, ctx_.DE.lo); break;
        case 0x4C: cpu_load8_reg(ctx_.BC.lo, ctx_.HL.hi); break;
        case 0x4D: cpu_load8_reg(ctx_.BC.lo, ctx_.HL.lo); break;
        case 0x50: cpu_load8_reg(ctx_.DE.hi, ctx_.BC.hi); break;
        case 0x51: cpu_load8_reg(ctx_.DE.hi, ctx_.BC.lo); break;
        case 0x52: cpu_load8_reg(ctx_.DE.hi, ctx_.DE.hi); break;
        case 0x53: cpu_load8_reg(ctx_.DE.hi, ctx_.DE.lo); break;
        case 0x54: cpu_load8_reg(ctx_.DE.hi, ctx_.HL.hi); break;
        case 0x55: cpu_load8_reg(ctx_.DE.hi, ctx_.HL.lo); break;
        case 0x58: cpu_load8_reg(ctx_.DE.lo, ctx_.BC.hi); break;
        case 0x59: cpu_load8_reg(ctx_.DE.lo, ctx_.BC.lo); break;
        case 0x5A: cpu_load8_reg(ctx_.DE.lo, ctx_.DE.hi); break;
        case 0x5B: cpu_load8_reg(ctx_.DE.lo, ctx_.DE.lo); break;
        case 0x5C: cpu_load8_reg(ctx_.DE.lo, ctx_.HL.hi); break;
        case 0x5D: cpu_load8_reg(ctx_.DE.lo, ctx_.HL.lo); break;
        case 0x60: cpu_load8_reg(ctx_.HL.hi, ctx_.BC.hi); break;
        case 0x61: cpu_load8_reg(ctx_.HL.hi, ctx_.BC.lo); break;
        case 0x62: cpu_load8_reg(ctx_.HL.hi, ctx_.DE.hi); break;
        case 0x63: cpu_load8_reg(ctx_.HL.hi, ctx_.DE.lo); break;
        case 0x64: cpu_load8_reg(ctx_.HL.hi, ctx_.HL.hi); break;
        case 0x65: cpu_load8_reg(ctx_.HL.hi, ctx_.HL.lo); break;
        case 0x68: cpu_load8_reg(ctx_.HL.lo, ctx_.BC.hi); break;
        case 0x69: cpu_load8_reg(ctx_.HL.lo, ctx_.BC.lo); break;
        case 0x6A: cpu_load8_reg(ctx_.HL.lo, ctx_.DE.hi); break;
        case 0x6B: cpu_load8_reg(ctx_.HL.lo, ctx_.DE.lo); break;
        case 0x6C: cpu_load8_reg(ctx_.HL.lo, ctx_.HL.hi); break;
        case 0x6D: cpu_load8_reg(ctx_.HL.lo, ctx_.HL.lo); break;
        case 0x47: cpu_load8_reg(ctx_.BC.hi, ctx_.AF.hi); break;
        case 0x4F: cpu_load8_reg(ctx_.BC.lo, ctx_.AF.hi); break;
        case 0x57: cpu_load8_reg(ctx_.DE.hi, ctx_.AF.hi); break;
        case 0x5F: cpu_load8_reg(ctx_.DE.lo, ctx_.AF.hi); break;
        case 0x67: cpu_load8_reg(ctx_.HL.hi, ctx_.AF.hi); break;
        case 0x6F: cpu_load8_reg(ctx_.HL.lo, ctx_.AF.hi); break;

        case 0x70: ctx_.write_memory(ctx_.HL.reg, ctx_.BC.hi); ctx_.opcode_cycle = 7; break;
        case 0x71: ctx_.write_memory(ctx_.HL.reg, ctx_.BC.lo); ctx_.opcode_cycle = 7; break;
        case 0x72: ctx_.write_memory(ctx_.HL.reg, ctx_.DE.hi); ctx_.opcode_cycle = 7; break;
        case 0x73: ctx_.write_memory(ctx_.HL.reg, ctx_.DE.lo); ctx_.opcode_cycle = 7; break;
        case 0x74: ctx_.write_memory(ctx_.HL.reg, ctx_.HL.hi); ctx_.opcode_cycle = 7; break;
        case 0x75: ctx_.write_memory(ctx_.HL.reg, ctx_.HL.lo); ctx_.opcode_cycle = 7; break;
        case 0x02: ctx_.write_memory(ctx_.BC.reg, ctx_.AF.hi); ctx_.opcode_cycle = 7; break;
        case 0x12: ctx_.write_memory(ctx_.DE.reg, ctx_.AF.hi); ctx_.opcode_cycle = 7; break;
        case 0x77: ctx_.write_memory(ctx_.HL.reg, ctx_.AF.hi); ctx_.opcode_cycle = 7; break;

        case 0x7E: cpu_load8_mem(ctx_.AF.hi, ctx_.HL.reg); break;
        case 0x46: cpu_load8_mem(ctx_.BC.hi, ctx_.HL.reg); break;
        case 0x4E: cpu_load8_mem(ctx_.BC.lo, ctx_.HL.reg); break;
        case 0x56: cpu_load8_mem(ctx_.DE.hi, ctx_.HL.reg); break;
        case 0x5E: cpu_load8_mem(ctx_.DE.lo, ctx_.HL.reg); break;
        case 0x66: cpu_load8_mem(ctx_.HL.hi, ctx_.HL.reg); break;
        case 0x6E: cpu_load8_mem(ctx_.HL.lo, ctx_.HL.reg); break;
        case 0x0A: cpu_load8_mem(ctx_.AF.hi, ctx_.BC.reg); break;
        case 0x1A: cpu_load8_mem(ctx_.AF.hi, ctx_.DE.reg); break;

        case 0x01: cpu_load16(ctx_.BC.reg); break;
        case 0x11: cpu_load16(ctx_.DE.reg); break;
        case 0x21: cpu_load16(ctx_.HL.reg); break;
        case 0x31: cpu_load16(ctx_.SP.reg); break;
        case 0xF9: ctx_.SP.reg = ctx_.HL.reg; ctx_.opcode_cycle = 2; break;

        case 0xF5: push_stack(ctx_.AF.reg); ctx_.opcode_cycle = 11; break;
        case 0xC5: push_stack(ctx_.BC.reg); ctx_.opcode_cycle = 11; break;
        case 0xD5: push_stack(ctx_.DE.reg); ctx_.opcode_cycle = 11; break;
        case 0xE5: push_stack(ctx_.HL.reg); ctx_.opcode_cycle = 11; break;

        case 0xF1: ctx_.AF.reg = pop_stack(); ctx_.opcode_cycle = 10; break;
        case 0xC1: ctx_.BC.reg = pop_stack(); ctx_.opcode_cycle = 10; break;
        case 0xD1: ctx_.DE.reg = pop_stack(); ctx_.opcode_cycle = 10; break;
        case 0xE1: ctx_.HL.reg = pop_stack(); ctx_.opcode_cycle = 10; break;

        case 0x87: cpu_add8(ctx_.AF.hi, ctx_.AF.hi, 4, false, false); break;
        case 0x80: cpu_add8(ctx_.AF.hi, ctx_.BC.hi, 4, false, false); break;
        case 0x81: cpu_add8(ctx_.AF.hi, ctx_.BC.lo, 4, false, false); break;
        case 0x82: cpu_add8(ctx_.AF.hi, ctx_.DE.hi, 4, false, false); break;
        case 0x83: cpu_add8(ctx_.AF.hi, ctx_.DE.lo, 4, false, false); break;
        case 0x84: cpu_add8(ctx_.AF.hi, ctx_.HL.hi, 4, false, false); break;
        case 0x85: cpu_add8(ctx_.AF.hi, ctx_.HL.lo, 4, false, false); break;
        case 0x86: cpu_add8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false, false); break;
        case 0xC6: cpu_add8(ctx_.AF.hi, 0, 8, true, false); break;

        case 0x8F: cpu_add8(ctx_.AF.hi, ctx_.AF.hi, 4, false, true); break;
        case 0x88: cpu_add8(ctx_.AF.hi, ctx_.BC.hi, 4, false, true); break;
        case 0x89: cpu_add8(ctx_.AF.hi, ctx_.BC.lo, 4, false, true); break;
        case 0x8A: cpu_add8(ctx_.AF.hi, ctx_.DE.hi, 4, false, true); break;
        case 0x8B: cpu_add8(ctx_.AF.hi, ctx_.DE.lo, 4, false, true); break;
        case 0x8C: cpu_add8(ctx_.AF.hi, ctx_.HL.hi, 4, false, true); break;
        case 0x8D: cpu_add8(ctx_.AF.hi, ctx_.HL.lo, 4, false, true); break;
        case 0x8E: cpu_add8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false, true); break;
        case 0xCE: cpu_add8(ctx_.AF.hi, 0, 7, true, true); break;

        case 0x97: cpu_sub8(ctx_.AF.hi, ctx_.AF.hi, 4, false, false); break;
        case 0x90: cpu_sub8(ctx_.AF.hi, ctx_.BC.hi, 4, false, false); break;
        case 0x91: cpu_sub8(ctx_.AF.hi, ctx_.BC.lo, 4, false, false); break;
        case 0x92: cpu_sub8(ctx_.AF.hi, ctx_.DE.hi, 4, false, false); break;
        case 0x93: cpu_sub8(ctx_.AF.hi, ctx_.DE.lo, 4, false, false); break;
        case 0x94: cpu_sub8(ctx_.AF.hi, ctx_.HL.hi, 4, false, false); break;
        case 0x95: cpu_sub8(ctx_.AF.hi, ctx_.HL.lo, 4, false, false); break;
        case 0x96: cpu_sub8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false, false); break;
        case 0xD6: cpu_sub8(ctx_.AF.hi, 0, 7, true, false); break;

        case 0x9F: cpu_sub8(ctx_.AF.hi, ctx_.AF.hi, 4, false, true); break;
        case 0x98: cpu_sub8(ctx_.AF.hi, ctx_.BC.hi, 4, false, true); break;
        case 0x99: cpu_sub8(ctx_.AF.hi, ctx_.BC.lo, 4, false, true); break;
        case 0x9A: cpu_sub8(ctx_.AF.hi, ctx_.DE.hi, 4, false, true); break;
        case 0x9B: cpu_sub8(ctx_.AF.hi, ctx_.DE.lo, 4, false, true); break;
        case 0x9C: cpu_sub8(ctx_.AF.hi, ctx_.HL.hi, 4, false, true); break;
        case 0x9D: cpu_sub8(ctx_.AF.hi, ctx_.HL.lo, 4, false, true); break;
        case 0x9E: cpu_sub8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false, true); break;
        case 0xDE: cpu_sub8(ctx_.AF.hi, 0, 7, true, true); break;

        case 0xA7: cpu_and8(ctx_.AF.hi, ctx_.AF.hi, 4, false); break;
        case 0xA0: cpu_and8(ctx_.AF.hi, ctx_.BC.hi, 4, false); break;
        case 0xA1: cpu_and8(ctx_.AF.hi, ctx_.BC.lo, 4, false); break;
        case 0xA2: cpu_and8(ctx_.AF.hi, ctx_.DE.hi, 4, false); break;
        case 0xA3: cpu_and8(ctx_.AF.hi, ctx_.DE.lo, 4, false); break;
        case 0xA4: cpu_and8(ctx_.AF.hi, ctx_.HL.hi, 4, false); break;
        case 0xA5: cpu_and8(ctx_.AF.hi, ctx_.HL.lo, 4, false); break;
        case 0xA6: cpu_and8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false); break;
        case 0xE6: cpu_and8(ctx_.AF.hi, 0, 7, true); break;

        case 0xB7: cpu_or8(ctx_.AF.hi, ctx_.AF.hi, 4, false); break;
        case 0xB0: cpu_or8(ctx_.AF.hi, ctx_.BC.hi, 4, false); break;
        case 0xB1: cpu_or8(ctx_.AF.hi, ctx_.BC.lo, 4, false); break;
        case 0xB2: cpu_or8(ctx_.AF.hi, ctx_.DE.hi, 4, false); break;
        case 0xB3: cpu_or8(ctx_.AF.hi, ctx_.DE.lo, 4, false); break;
        case 0xB4: cpu_or8(ctx_.AF.hi, ctx_.HL.hi, 4, false); break;
        case 0xB5: cpu_or8(ctx_.AF.hi, ctx_.HL.lo, 4, false); break;
        case 0xB6: cpu_or8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false); break;
        case 0xF6: cpu_or8(ctx_.AF.hi, 0, 7, true); break;

        case 0xAF: cpu_xor8(ctx_.AF.hi, ctx_.AF.hi, 4, false); break;
        case 0xA8: cpu_xor8(ctx_.AF.hi, ctx_.BC.hi, 4, false); break;
        case 0xA9: cpu_xor8(ctx_.AF.hi, ctx_.BC.lo, 4, false); break;
        case 0xAA: cpu_xor8(ctx_.AF.hi, ctx_.DE.hi, 4, false); break;
        case 0xAB: cpu_xor8(ctx_.AF.hi, ctx_.DE.lo, 4, false); break;
        case 0xAC: cpu_xor8(ctx_.AF.hi, ctx_.HL.hi, 4, false); break;
        case 0xAD: cpu_xor8(ctx_.AF.hi, ctx_.HL.lo, 4, false); break;
        case 0xAE: cpu_xor8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false); break;
        case 0xEE: cpu_xor8(ctx_.AF.hi, 0, 7, true); break;

        case 0xBF: cpu_cp8(ctx_.AF.hi, ctx_.AF.hi, 4, false); break;
        case 0xB8: cpu_cp8(ctx_.AF.hi, ctx_.BC.hi, 4, false); break;
        case 0xB9: cpu_cp8(ctx_.AF.hi, ctx_.BC.lo, 4, false); break;
        case 0xBA: cpu_cp8(ctx_.AF.hi, ctx_.DE.hi, 4, false); break;
        case 0xBB: cpu_cp8(ctx_.AF.hi, ctx_.DE.lo, 4, false); break;
        case 0xBC: cpu_cp8(ctx_.AF.hi, ctx_.HL.hi, 4, false); break;
        case 0xBD: cpu_cp8(ctx_.AF.hi, ctx_.HL.lo, 4, false); break;
        case 0xBE: cpu_cp8(ctx_.AF.hi, ctx_.read_memory(ctx_.HL.reg), 7, false); break;
        case 0xFE: cpu_cp8(ctx_.AF.hi, 0, 7, true); break;

        case 0x3C: cpu_inc8(ctx_.AF.hi, 4); break;
        case 0x04: cpu_inc8(ctx_.BC.hi, 4); break;
        case 0x0C: cpu_inc8(ctx_.BC.lo, 4); break;
        case 0x14: cpu_inc8(ctx_.DE.hi, 4); break;
        case 0x1C: cpu_inc8(ctx_.DE.lo, 4); break;
        case 0x24: cpu_inc8(ctx_.HL.hi, 4); break;
        case 0x2C: cpu_inc8(ctx_.HL.lo, 4); break;
        case 0x34: cpu_inc8_mem(ctx_.HL.reg, 11); break;

        case 0x3D: cpu_dec8(ctx_.AF.hi, 4); break;
        case 0x05: cpu_dec8(ctx_.BC.hi, 4); break;
        case 0x0D: cpu_dec8(ctx_.BC.lo, 4); break;
        case 0x15: cpu_dec8(ctx_.DE.hi, 4); break;
        case 0x1D: cpu_dec8(ctx_.DE.lo, 4); break;
        case 0x25: cpu_dec8(ctx_.HL.hi, 4); break;
        case 0x2D: cpu_dec8(ctx_.HL.lo, 4); break;
        case 0x35: cpu_dec8_mem(ctx_.HL.reg, 11); break;

        case 0x09: cpu_add16(ctx_.HL.reg, ctx_.BC.reg, 11, false); break;
        case 0x19: cpu_add16(ctx_.HL.reg, ctx_.DE.reg, 11, false); break;
        case 0x29: cpu_add16(ctx_.HL.reg, ctx_.HL.reg, 11, false); break;
        case 0x39: cpu_add16(ctx_.HL.reg, ctx_.SP.reg, 11, false); break;

        case 0x03: cpu_inc16(ctx_.BC.reg, 6); break;
        case 0x13: cpu_inc16(ctx_.DE.reg, 6); break;
        case 0x23: cpu_inc16(ctx_.HL.reg, 6); break;
        case 0x33: cpu_inc16(ctx_.SP.reg, 6); break;

        case 0x0B: cpu_dec16(ctx_.BC.reg, 6); break;
        case 0x1B: cpu_dec16(ctx_.DE.reg, 6); break;
        case 0x2B: cpu_dec16(ctx_.HL.reg, 6); break;
        case 0x3B: cpu_dec16(ctx_.SP.reg, 6); break;

        case 0xE9: ctx_.opcode_cycle = 4; ctx_.PC = ctx_.HL.reg; break;
        case 0xC3: cpu_jump(false, 0, false); break;
        case 0xC2: cpu_jump(true, FLAG_Z, false); break;
        case 0xCA: cpu_jump(true, FLAG_Z, true); break;
        case 0xD2: cpu_jump(true, FLAG_C, false); break;
        case 0xDA: cpu_jump(true, FLAG_C, true); break;
        case 0xFA: cpu_jump(true, FLAG_S, true); break;
        case 0xF2: cpu_jump(true, FLAG_S, false); break;
        case 0xE2: cpu_jump(true, FLAG_PV, false); break;
        case 0xEA: cpu_jump(true, FLAG_PV, true); break;
        case 0x10: cpu_djnz(); break;

        case 0x18: cpu_jr(false, 0, false); break;
        case 0x20: cpu_jr(true, FLAG_Z, false); break;
        case 0x28: cpu_jr(true, FLAG_Z, true); break;
        case 0x30: cpu_jr(true, FLAG_C, false); break;
        case 0x38: cpu_jr(true, FLAG_C, true); break;

        case 0xCD: cpu_call(false, 0, false); break;
        case 0xC4: cpu_call(true, FLAG_Z, false); break;
        case 0xCC: cpu_call(true, FLAG_Z, true); break;
        case 0xD4: cpu_call(true, FLAG_C, false); break;
        case 0xDC: cpu_call(true, FLAG_C, true); break;
        case 0xE4: cpu_call(true, FLAG_PV, false); break;
        case 0xEC: cpu_call(true, FLAG_PV, true); break;
        case 0xF4: cpu_call(true, FLAG_S, false); break;
        case 0xFC: cpu_call(true, FLAG_S, true); break;

        case 0xC9: cpu_ret(false, 0, false); ctx_.opcode_cycle = 10; break;
        case 0xC0: cpu_ret(true, FLAG_Z, false); break;
        case 0xC8: cpu_ret(true, FLAG_Z, true); break;
        case 0xD0: cpu_ret(true, FLAG_C, false); break;
        case 0xD8: cpu_ret(true, FLAG_C, true); break;
        case 0xF8: cpu_ret(true, FLAG_S, true); break;
        case 0xE8: cpu_ret(true, FLAG_PV, true); break;
        case 0xE0: cpu_ret(true, FLAG_PV, false); break;
        case 0xF0: cpu_ret(true, FLAG_S, false); break;

        case 0xC7: cpu_rst(0x00); break;
        case 0xCF: cpu_rst(0x08); break;
        case 0xD7: cpu_rst(0x10); break;
        case 0xDF: cpu_rst(0x18); break;
        case 0xE7: cpu_rst(0x20); break;
        case 0xEF: cpu_rst(0x28); break;
        case 0xF7: cpu_rst(0x30); break;
        case 0xFF: cpu_rst(0x38); break;

        case 0x07: cpu_rlc(ctx_.AF.hi, true); break;
        case 0x0F: cpu_rrc(ctx_.AF.hi, true); break;
        case 0x17: cpu_rl(ctx_.AF.hi, true); break;
        case 0x1F: cpu_rr(ctx_.AF.hi, true); break;

        case 0xCB: execute_cb(); break;
        case 0xED: execute_ed(); break;
        case 0xF3: ctx_.IFF1 = false; ctx_.IFF2 = false; ctx_.opcode_cycle = 4; break;

        case 0xD3: cpu_out_imm(ctx_.AF.hi); break;
        case 0xDB: cpu_in_imm(ctx_.AF.hi); break;

        case 0xEB: cpu_exchange(ctx_.DE.reg, ctx_.HL.reg); break;
        case 0x08: cpu_exchange(ctx_.AF.reg, ctx_.AF_prime.reg); break;

        case 0xFB: ctx_.EI_pending = true; ctx_.opcode_cycle = 4; break;

        case 0x22: cpu_load_nnn(ctx_.HL.reg); break;

        case 0x76: ctx_.halted = true; ctx_.opcode_cycle = 1; break;

        case 0xE3: {
            Byte nhi = ctx_.read_memory(ctx_.SP.reg + 1);
            Byte nlo = ctx_.read_memory(ctx_.SP.reg);
            Byte h = ctx_.HL.hi;
            Byte l = ctx_.HL.lo;
            ctx_.HL.hi = nhi;
            ctx_.HL.lo = nlo;
            ctx_.write_memory(static_cast<Word>(ctx_.SP.reg + 1), h);
            ctx_.write_memory(ctx_.SP.reg, l);
            ctx_.opcode_cycle = 19;
        } break;

        case 0xDD: execute_ddfd(true); break;
        case 0xFD: execute_ddfd(false); break;

        case 0xD9: {
            Word bt = ctx_.BC.reg, dt = ctx_.DE.reg, ht = ctx_.HL.reg;
            ctx_.BC.reg = ctx_.BC_prime.reg;
            ctx_.DE.reg = ctx_.DE_prime.reg;
            ctx_.HL.reg = ctx_.HL_prime.reg;
            ctx_.BC_prime.reg = bt;
            ctx_.DE_prime.reg = dt;
            ctx_.HL_prime.reg = ht;
            ctx_.opcode_cycle = 4;
        } break;

        case 0x2A: cpu_load_reg_nnn(ctx_.HL.reg); break;

        case 0x2F:
            ctx_.opcode_cycle = 4;
            ctx_.AF.hi ^= 0xFF;
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_N);
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
            break;

        case 0x3A: {
            Word nn = read_word();
            ctx_.PC += 2;
            ctx_.opcode_cycle = 13;
            ctx_.AF.hi = ctx_.read_memory(nn);
        } break;

        case 0x32: {
            Word nn = read_word();
            ctx_.PC += 2;
            ctx_.write_memory(nn, ctx_.AF.hi);
            ctx_.opcode_cycle = 13;
        } break;

        case 0x36: {
            ctx_.opcode_cycle = 10;
            Byte n = ctx_.read_memory(ctx_.PC);
            ctx_.PC++;
            ctx_.write_memory(ctx_.HL.reg, n);
        } break;

        case 0x3F:
            ctx_.opcode_cycle = 4;
            if (test_bit(ctx_.AF.lo, FLAG_C)) {
                ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_C);
                ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_H);
            } else {
                ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
                ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
            }
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
            break;

        case 0x27: cpu_daa(); break;

        case 0x37:
            ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_C);
            ctx_.opcode_cycle = 4;
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H);
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
            break;

        default: {
            char buf[255];
            snprintf(buf, sizeof(buf), "Unhandled opcode %02x", opcode);
            Logger::instance()->log(buf, true);
            assert(false);
        } break;
    }
}

inline void Z80::execute_cb() {
    increment_R();
    Byte opcode = ctx_.read_memory(ctx_.PC);
    log_inst(opcode, "CB", false);
    ctx_.PC++;

    switch (opcode) {
        case 0x00: cpu_rlc(ctx_.BC.hi, false); break;
        case 0x01: cpu_rlc(ctx_.BC.lo, false); break;
        case 0x02: cpu_rlc(ctx_.DE.hi, false); break;
        case 0x03: cpu_rlc(ctx_.DE.lo, false); break;
        case 0x04: cpu_rlc(ctx_.HL.hi, false); break;
        case 0x05: cpu_rlc(ctx_.HL.lo, false); break;
        case 0x06: cpu_rlc_mem(ctx_.HL.reg, false); break;
        case 0x07: cpu_rlc(ctx_.AF.hi, false); break;
        case 0x08: cpu_rrc(ctx_.BC.hi, false); break;
        case 0x09: cpu_rrc(ctx_.BC.lo, false); break;
        case 0x0A: cpu_rrc(ctx_.DE.hi, false); break;
        case 0x0B: cpu_rrc(ctx_.DE.lo, false); break;
        case 0x0C: cpu_rrc(ctx_.HL.hi, false); break;
        case 0x0D: cpu_rrc(ctx_.HL.lo, false); break;
        case 0x0E: cpu_rrc_mem(ctx_.HL.reg, false); break;
        case 0x0F: cpu_rrc(ctx_.AF.hi, false); break;

        case 0x10: cpu_rl(ctx_.BC.hi, false); break;
        case 0x11: cpu_rl(ctx_.BC.lo, false); break;
        case 0x12: cpu_rl(ctx_.DE.hi, false); break;
        case 0x13: cpu_rl(ctx_.DE.lo, false); break;
        case 0x14: cpu_rl(ctx_.HL.hi, false); break;
        case 0x15: cpu_rl(ctx_.HL.lo, false); break;
        case 0x16: cpu_rl_mem(ctx_.HL.reg, false); break;
        case 0x17: cpu_rl(ctx_.AF.hi, false); break;

        case 0x18: cpu_rr(ctx_.BC.hi, false); break;
        case 0x19: cpu_rr(ctx_.BC.lo, false); break;
        case 0x1A: cpu_rr(ctx_.DE.hi, false); break;
        case 0x1B: cpu_rr(ctx_.DE.lo, false); break;
        case 0x1C: cpu_rr(ctx_.HL.hi, false); break;
        case 0x1D: cpu_rr(ctx_.HL.lo, false); break;
        case 0x1E: cpu_rr_mem(ctx_.HL.reg, false); break;
        case 0x1F: cpu_rr(ctx_.AF.hi, false); break;

        case 0x20: cpu_sla(ctx_.BC.hi); break;
        case 0x21: cpu_sla(ctx_.BC.lo); break;
        case 0x22: cpu_sla(ctx_.DE.hi); break;
        case 0x23: cpu_sla(ctx_.DE.lo); break;
        case 0x24: cpu_sla(ctx_.HL.hi); break;
        case 0x25: cpu_sla(ctx_.HL.lo); break;
        case 0x26: cpu_sla_mem(ctx_.HL.reg); break;
        case 0x27: cpu_sla(ctx_.AF.hi); break;

        case 0x28: cpu_sra(ctx_.BC.hi); break;
        case 0x29: cpu_sra(ctx_.BC.lo); break;
        case 0x2A: cpu_sra(ctx_.DE.hi); break;
        case 0x2B: cpu_sra(ctx_.DE.lo); break;
        case 0x2C: cpu_sra(ctx_.HL.hi); break;
        case 0x2D: cpu_sra(ctx_.HL.lo); break;
        case 0x2E: cpu_sra_mem(ctx_.HL.reg); break;
        case 0x2F: cpu_sra(ctx_.AF.hi); break;

        case 0x30: cpu_sll(ctx_.BC.hi); break;
        case 0x31: cpu_sll(ctx_.BC.lo); break;
        case 0x32: cpu_sll(ctx_.DE.hi); break;
        case 0x33: cpu_sll(ctx_.DE.lo); break;
        case 0x34: cpu_sll(ctx_.HL.hi); break;
        case 0x35: cpu_sll(ctx_.HL.lo); break;
        case 0x36: cpu_sll_mem(ctx_.HL.reg); break;
        case 0x37: cpu_sll(ctx_.AF.hi); break;

        case 0x38: cpu_srl(ctx_.BC.hi); break;
        case 0x39: cpu_srl(ctx_.BC.lo); break;
        case 0x3A: cpu_srl(ctx_.DE.hi); break;
        case 0x3B: cpu_srl(ctx_.DE.lo); break;
        case 0x3C: cpu_srl(ctx_.HL.hi); break;
        case 0x3D: cpu_srl(ctx_.HL.lo); break;
        case 0x3E: cpu_srl_mem(ctx_.HL.reg); break;
        case 0x3F: cpu_srl(ctx_.AF.hi); break;

        case 0x40: cpu_bit(ctx_.BC.hi, 0, 8); break;
        case 0x41: cpu_bit(ctx_.BC.lo, 0, 8); break;
        case 0x42: cpu_bit(ctx_.DE.hi, 0, 8); break;
        case 0x43: cpu_bit(ctx_.DE.lo, 0, 8); break;
        case 0x44: cpu_bit(ctx_.HL.hi, 0, 8); break;
        case 0x45: cpu_bit(ctx_.HL.lo, 0, 8); break;
        case 0x46: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 0, 12); break;
        case 0x47: cpu_bit(ctx_.AF.hi, 0, 8); break;
        case 0x48: cpu_bit(ctx_.BC.hi, 1, 8); break;
        case 0x49: cpu_bit(ctx_.BC.lo, 1, 8); break;
        case 0x4A: cpu_bit(ctx_.DE.hi, 1, 8); break;
        case 0x4B: cpu_bit(ctx_.DE.lo, 1, 8); break;
        case 0x4C: cpu_bit(ctx_.HL.hi, 1, 8); break;
        case 0x4D: cpu_bit(ctx_.HL.lo, 1, 8); break;
        case 0x4E: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 1, 12); break;
        case 0x4F: cpu_bit(ctx_.AF.hi, 1, 8); break;
        case 0x50: cpu_bit(ctx_.BC.hi, 2, 8); break;
        case 0x51: cpu_bit(ctx_.BC.lo, 2, 8); break;
        case 0x52: cpu_bit(ctx_.DE.hi, 2, 8); break;
        case 0x53: cpu_bit(ctx_.DE.lo, 2, 8); break;
        case 0x54: cpu_bit(ctx_.HL.hi, 2, 8); break;
        case 0x55: cpu_bit(ctx_.HL.lo, 2, 8); break;
        case 0x56: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 2, 12); break;
        case 0x57: cpu_bit(ctx_.AF.hi, 2, 8); break;
        case 0x58: cpu_bit(ctx_.BC.hi, 3, 8); break;
        case 0x59: cpu_bit(ctx_.BC.lo, 3, 8); break;
        case 0x5A: cpu_bit(ctx_.DE.hi, 3, 8); break;
        case 0x5B: cpu_bit(ctx_.DE.lo, 3, 8); break;
        case 0x5C: cpu_bit(ctx_.HL.hi, 3, 8); break;
        case 0x5D: cpu_bit(ctx_.HL.lo, 3, 8); break;
        case 0x5E: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 3, 12); break;
        case 0x5F: cpu_bit(ctx_.AF.hi, 3, 8); break;
        case 0x60: cpu_bit(ctx_.BC.hi, 4, 8); break;
        case 0x61: cpu_bit(ctx_.BC.lo, 4, 8); break;
        case 0x62: cpu_bit(ctx_.DE.hi, 4, 8); break;
        case 0x63: cpu_bit(ctx_.DE.lo, 4, 8); break;
        case 0x64: cpu_bit(ctx_.HL.hi, 4, 8); break;
        case 0x65: cpu_bit(ctx_.HL.lo, 4, 8); break;
        case 0x66: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 4, 12); break;
        case 0x67: cpu_bit(ctx_.AF.hi, 4, 8); break;
        case 0x68: cpu_bit(ctx_.BC.hi, 5, 8); break;
        case 0x69: cpu_bit(ctx_.BC.lo, 5, 8); break;
        case 0x6A: cpu_bit(ctx_.DE.hi, 5, 8); break;
        case 0x6B: cpu_bit(ctx_.DE.lo, 5, 8); break;
        case 0x6C: cpu_bit(ctx_.HL.hi, 5, 8); break;
        case 0x6D: cpu_bit(ctx_.HL.lo, 5, 8); break;
        case 0x6E: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 5, 12); break;
        case 0x6F: cpu_bit(ctx_.AF.hi, 5, 8); break;
        case 0x70: cpu_bit(ctx_.BC.hi, 6, 8); break;
        case 0x71: cpu_bit(ctx_.BC.lo, 6, 8); break;
        case 0x72: cpu_bit(ctx_.DE.hi, 6, 8); break;
        case 0x73: cpu_bit(ctx_.DE.lo, 6, 8); break;
        case 0x74: cpu_bit(ctx_.HL.hi, 6, 8); break;
        case 0x75: cpu_bit(ctx_.HL.lo, 6, 8); break;
        case 0x76: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 6, 12); break;
        case 0x77: cpu_bit(ctx_.AF.hi, 6, 8); break;
        case 0x78: cpu_bit(ctx_.BC.hi, 7, 8); break;
        case 0x79: cpu_bit(ctx_.BC.lo, 7, 8); break;
        case 0x7A: cpu_bit(ctx_.DE.hi, 7, 8); break;
        case 0x7B: cpu_bit(ctx_.DE.lo, 7, 8); break;
        case 0x7C: cpu_bit(ctx_.HL.hi, 7, 8); break;
        case 0x7D: cpu_bit(ctx_.HL.lo, 7, 8); break;
        case 0x7E: cpu_bit(ctx_.read_memory(ctx_.HL.reg), 7, 12); break;
        case 0x7F: cpu_bit(ctx_.AF.hi, 7, 8); break;

        case 0x80: cpu_res(ctx_.BC.hi, 0); break;
        case 0x81: cpu_res(ctx_.BC.lo, 0); break;
        case 0x82: cpu_res(ctx_.DE.hi, 0); break;
        case 0x83: cpu_res(ctx_.DE.lo, 0); break;
        case 0x84: cpu_res(ctx_.HL.hi, 0); break;
        case 0x85: cpu_res(ctx_.HL.lo, 0); break;
        case 0x86: cpu_res_mem(ctx_.HL.reg, 0); break;
        case 0x87: cpu_res(ctx_.AF.hi, 0); break;
        case 0x88: cpu_res(ctx_.BC.hi, 1); break;
        case 0x89: cpu_res(ctx_.BC.lo, 1); break;
        case 0x8A: cpu_res(ctx_.DE.hi, 1); break;
        case 0x8B: cpu_res(ctx_.DE.lo, 1); break;
        case 0x8C: cpu_res(ctx_.HL.hi, 1); break;
        case 0x8D: cpu_res(ctx_.HL.lo, 1); break;
        case 0x8E: cpu_res_mem(ctx_.HL.reg, 1); break;
        case 0x8F: cpu_res(ctx_.AF.hi, 1); break;
        case 0x90: cpu_res(ctx_.BC.hi, 2); break;
        case 0x91: cpu_res(ctx_.BC.lo, 2); break;
        case 0x92: cpu_res(ctx_.DE.hi, 2); break;
        case 0x93: cpu_res(ctx_.DE.lo, 2); break;
        case 0x94: cpu_res(ctx_.HL.hi, 2); break;
        case 0x95: cpu_res(ctx_.HL.lo, 2); break;
        case 0x96: cpu_res_mem(ctx_.HL.reg, 2); break;
        case 0x97: cpu_res(ctx_.AF.hi, 2); break;
        case 0x98: cpu_res(ctx_.BC.hi, 3); break;
        case 0x99: cpu_res(ctx_.BC.lo, 3); break;
        case 0x9A: cpu_res(ctx_.DE.hi, 3); break;
        case 0x9B: cpu_res(ctx_.DE.lo, 3); break;
        case 0x9C: cpu_res(ctx_.HL.hi, 3); break;
        case 0x9D: cpu_res(ctx_.HL.lo, 3); break;
        case 0x9E: cpu_res_mem(ctx_.HL.reg, 3); break;
        case 0x9F: cpu_res(ctx_.AF.hi, 3); break;
        case 0xA0: cpu_res(ctx_.BC.hi, 4); break;
        case 0xA1: cpu_res(ctx_.BC.lo, 4); break;
        case 0xA2: cpu_res(ctx_.DE.hi, 4); break;
        case 0xA3: cpu_res(ctx_.DE.lo, 4); break;
        case 0xA4: cpu_res(ctx_.HL.hi, 4); break;
        case 0xA5: cpu_res(ctx_.HL.lo, 4); break;
        case 0xA6: cpu_res_mem(ctx_.HL.reg, 4); break;
        case 0xA7: cpu_res(ctx_.AF.hi, 4); break;
        case 0xA8: cpu_res(ctx_.BC.hi, 5); break;
        case 0xA9: cpu_res(ctx_.BC.lo, 5); break;
        case 0xAA: cpu_res(ctx_.DE.hi, 5); break;
        case 0xAB: cpu_res(ctx_.DE.lo, 5); break;
        case 0xAC: cpu_res(ctx_.HL.hi, 5); break;
        case 0xAD: cpu_res(ctx_.HL.lo, 5); break;
        case 0xAE: cpu_res_mem(ctx_.HL.reg, 5); break;
        case 0xAF: cpu_res(ctx_.AF.hi, 5); break;
        case 0xB0: cpu_res(ctx_.BC.hi, 6); break;
        case 0xB1: cpu_res(ctx_.BC.lo, 6); break;
        case 0xB2: cpu_res(ctx_.DE.hi, 6); break;
        case 0xB3: cpu_res(ctx_.DE.lo, 6); break;
        case 0xB4: cpu_res(ctx_.HL.hi, 6); break;
        case 0xB5: cpu_res(ctx_.HL.lo, 6); break;
        case 0xB6: cpu_res_mem(ctx_.HL.reg, 6); break;
        case 0xB7: cpu_res(ctx_.AF.hi, 6); break;
        case 0xB8: cpu_res(ctx_.BC.hi, 7); break;
        case 0xB9: cpu_res(ctx_.BC.lo, 7); break;
        case 0xBA: cpu_res(ctx_.DE.hi, 7); break;
        case 0xBB: cpu_res(ctx_.DE.lo, 7); break;
        case 0xBC: cpu_res(ctx_.HL.hi, 7); break;
        case 0xBD: cpu_res(ctx_.HL.lo, 7); break;
        case 0xBE: cpu_res_mem(ctx_.HL.reg, 7); break;
        case 0xBF: cpu_res(ctx_.AF.hi, 7); break;

        case 0xC0: cpu_set(ctx_.BC.hi, 0); break;
        case 0xC1: cpu_set(ctx_.BC.lo, 0); break;
        case 0xC2: cpu_set(ctx_.DE.hi, 0); break;
        case 0xC3: cpu_set(ctx_.DE.lo, 0); break;
        case 0xC4: cpu_set(ctx_.HL.hi, 0); break;
        case 0xC5: cpu_set(ctx_.HL.lo, 0); break;
        case 0xC6: cpu_set_mem(ctx_.HL.reg, 0); break;
        case 0xC7: cpu_set(ctx_.AF.hi, 0); break;
        case 0xC8: cpu_set(ctx_.BC.hi, 1); break;
        case 0xC9: cpu_set(ctx_.BC.lo, 1); break;
        case 0xCA: cpu_set(ctx_.DE.hi, 1); break;
        case 0xCB: cpu_set(ctx_.DE.lo, 1); break;
        case 0xCC: cpu_set(ctx_.HL.hi, 1); break;
        case 0xCD: cpu_set(ctx_.HL.lo, 1); break;
        case 0xCE: cpu_set_mem(ctx_.HL.reg, 1); break;
        case 0xCF: cpu_set(ctx_.AF.hi, 1); break;
        case 0xD0: cpu_set(ctx_.BC.hi, 2); break;
        case 0xD1: cpu_set(ctx_.BC.lo, 2); break;
        case 0xD2: cpu_set(ctx_.DE.hi, 2); break;
        case 0xD3: cpu_set(ctx_.DE.lo, 2); break;
        case 0xD4: cpu_set(ctx_.HL.hi, 2); break;
        case 0xD5: cpu_set(ctx_.HL.lo, 2); break;
        case 0xD6: cpu_set_mem(ctx_.HL.reg, 2); break;
        case 0xD7: cpu_set(ctx_.AF.hi, 2); break;
        case 0xD8: cpu_set(ctx_.BC.hi, 3); break;
        case 0xD9: cpu_set(ctx_.BC.lo, 3); break;
        case 0xDA: cpu_set(ctx_.DE.hi, 3); break;
        case 0xDB: cpu_set(ctx_.DE.lo, 3); break;
        case 0xDC: cpu_set(ctx_.HL.hi, 3); break;
        case 0xDD: cpu_set(ctx_.HL.lo, 3); break;
        case 0xDE: cpu_set_mem(ctx_.HL.reg, 3); break;
        case 0xDF: cpu_set(ctx_.AF.hi, 3); break;
        case 0xE0: cpu_set(ctx_.BC.hi, 4); break;
        case 0xE1: cpu_set(ctx_.BC.lo, 4); break;
        case 0xE2: cpu_set(ctx_.DE.hi, 4); break;
        case 0xE3: cpu_set(ctx_.DE.lo, 4); break;
        case 0xE4: cpu_set(ctx_.HL.hi, 4); break;
        case 0xE5: cpu_set(ctx_.HL.lo, 4); break;
        case 0xE6: cpu_set_mem(ctx_.HL.reg, 4); break;
        case 0xE7: cpu_set(ctx_.AF.hi, 4); break;
        case 0xE8: cpu_set(ctx_.BC.hi, 5); break;
        case 0xE9: cpu_set(ctx_.BC.lo, 5); break;
        case 0xEA: cpu_set(ctx_.DE.hi, 5); break;
        case 0xEB: cpu_set(ctx_.DE.lo, 5); break;
        case 0xEC: cpu_set(ctx_.HL.hi, 5); break;
        case 0xED: cpu_set(ctx_.HL.lo, 5); break;
        case 0xEE: cpu_set_mem(ctx_.HL.reg, 5); break;
        case 0xEF: cpu_set(ctx_.AF.hi, 5); break;
        case 0xF0: cpu_set(ctx_.BC.hi, 6); break;
        case 0xF1: cpu_set(ctx_.BC.lo, 6); break;
        case 0xF2: cpu_set(ctx_.DE.hi, 6); break;
        case 0xF3: cpu_set(ctx_.DE.lo, 6); break;
        case 0xF4: cpu_set(ctx_.HL.hi, 6); break;
        case 0xF5: cpu_set(ctx_.HL.lo, 6); break;
        case 0xF6: cpu_set_mem(ctx_.HL.reg, 6); break;
        case 0xF7: cpu_set(ctx_.AF.hi, 6); break;
        case 0xF8: cpu_set(ctx_.BC.hi, 7); break;
        case 0xF9: cpu_set(ctx_.BC.lo, 7); break;
        case 0xFA: cpu_set(ctx_.DE.hi, 7); break;
        case 0xFB: cpu_set(ctx_.DE.lo, 7); break;
        case 0xFC: cpu_set(ctx_.HL.hi, 7); break;
        case 0xFD: cpu_set(ctx_.HL.lo, 7); break;
        case 0xFE: cpu_set_mem(ctx_.HL.reg, 7); break;
        case 0xFF: cpu_set(ctx_.AF.hi, 7); break;

        default: {
            char buf[255];
            snprintf(buf, sizeof(buf), "Unhandled CB opcode %02x", opcode);
            Logger::instance()->log(buf, true);
            assert(false);
        } break;
    }
}
