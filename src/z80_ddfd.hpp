#pragma once

#include "z80.hpp"
#include "z80_opcodes.hpp"
#include "logger.hpp"
#include <cassert>
#include <cstdio>

inline void Z80::execute_ed() {
    increment_R();
    Byte opcode = ctx_.read_memory(ctx_.PC);
    log_inst(opcode, "ED", false);
    ctx_.PC++;

    switch (opcode) {
        case 0x40: cpu_in(ctx_.BC.hi); break;
        case 0x41: cpu_out(ctx_.BC.lo, ctx_.BC.hi); break;
        case 0x42: cpu_sub16(ctx_.HL.reg, ctx_.BC.reg, 15, true); break;
        case 0x43: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.write_memory(nn, ctx_.BC.lo);
            ctx_.write_memory(static_cast<Word>(nn + 1), ctx_.BC.hi);
            ctx_.opcode_cycle = 20;
        } break;
        case 0x44: cpu_neg(); break;
        case 0x45: ctx_.PC = pop_stack(); ctx_.IFF1 = ctx_.IFF2; ctx_.NMI_servicing = false; ctx_.opcode_cycle = 14; break;
        case 0x46: ctx_.interrupt_mode = 0; ctx_.opcode_cycle = 8; break;
        case 0x47: ctx_.I = ctx_.AF.hi; ctx_.opcode_cycle = 9; break;

        case 0x48: cpu_in(ctx_.BC.lo); break;
        case 0x49: cpu_out(ctx_.BC.lo, ctx_.BC.lo); break;
        case 0x4A: cpu_add16(ctx_.HL.reg, ctx_.BC.reg, 15, true); break;
        case 0x4B: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.BC.lo = ctx_.read_memory(nn);
            ctx_.BC.hi = ctx_.read_memory(static_cast<Word>(nn + 1));
            ctx_.opcode_cycle = 20;
        } break;
        case 0x4D: ctx_.PC = pop_stack(); ctx_.IFF1 = ctx_.IFF2; ctx_.NMI_servicing = false; ctx_.opcode_cycle = 14; break;
        case 0x4E: ctx_.interrupt_mode = 0; ctx_.opcode_cycle = 8; break;
        case 0x4F: ctx_.R = ctx_.AF.hi; ctx_.opcode_cycle = 9; break;

        case 0x50: cpu_in(ctx_.DE.hi); break;
        case 0x51: cpu_out(ctx_.BC.lo, ctx_.DE.hi); break;
        case 0x52: cpu_sub16(ctx_.HL.reg, ctx_.DE.reg, 15, true); break;
        case 0x53: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.write_memory(nn, ctx_.DE.lo);
            ctx_.write_memory(static_cast<Word>(nn + 1), ctx_.DE.hi);
            ctx_.opcode_cycle = 20;
        } break;
        case 0x56: ctx_.interrupt_mode = 1; ctx_.opcode_cycle = 8; break;
        case 0x57: ctx_.AF.hi = ctx_.I; ctx_.AF.lo = 0;
            cpu_ld_a_i(); break;

        case 0x58: cpu_in(ctx_.DE.lo); break;
        case 0x59: cpu_out(ctx_.BC.lo, ctx_.DE.lo); break;
        case 0x5A: cpu_add16(ctx_.HL.reg, ctx_.DE.reg, 15, true); break;
        case 0x5B: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.DE.lo = ctx_.read_memory(nn);
            ctx_.DE.hi = ctx_.read_memory(static_cast<Word>(nn + 1));
            ctx_.opcode_cycle = 20;
        } break;
        case 0x5E: ctx_.interrupt_mode = 2; ctx_.opcode_cycle = 8; break;
        case 0x5F: ctx_.AF.hi = ctx_.R; ctx_.AF.lo = 0;
            cpu_ld_a_r(); break;

        case 0x60: cpu_in(ctx_.HL.hi); break;
        case 0x61: cpu_out(ctx_.BC.lo, ctx_.HL.hi); break;
        case 0x62: cpu_sub16(ctx_.HL.reg, ctx_.HL.reg, 15, true); break;
        case 0x63: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.write_memory(nn, ctx_.HL.lo);
            ctx_.write_memory(static_cast<Word>(nn + 1), ctx_.HL.hi);
            ctx_.opcode_cycle = 20;
        } break;
        case 0x67: cpu_rrd(); break;

        case 0x68: cpu_in(ctx_.HL.lo); break;
        case 0x69: cpu_out(ctx_.BC.lo, ctx_.HL.lo); break;
        case 0x6A: cpu_add16(ctx_.HL.reg, ctx_.HL.reg, 15, true); break;
        case 0x6B: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.HL.lo = ctx_.read_memory(nn);
            ctx_.HL.hi = ctx_.read_memory(static_cast<Word>(nn + 1));
            ctx_.opcode_cycle = 20;
        } break;
        case 0x6F: cpu_rld(); break;

        case 0x70: {
            Byte val = ctx_.read_io(ctx_.BC.lo); ctx_.opcode_cycle = 12;
            if (test_bit(val, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
            if (val == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H); ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
            int pc = bit_count(val, 8);
            if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV);
        } break;
        case 0x71: ctx_.write_io(ctx_.BC.lo, 0); ctx_.opcode_cycle = 12; break;
        case 0x72: cpu_sub16(ctx_.HL.reg, ctx_.SP.reg, 15, true); break;
        case 0x73: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.write_memory(nn, ctx_.SP.lo);
            ctx_.write_memory(static_cast<Word>(nn + 1), ctx_.SP.hi);
            ctx_.opcode_cycle = 20;
        } break;
        case 0x76: ctx_.interrupt_mode = 1; ctx_.opcode_cycle = 8; break;

        case 0x78: ctx_.AF.hi = ctx_.read_io(ctx_.BC.lo);
            ctx_.opcode_cycle = 12;
            if (test_bit(ctx_.AF.hi, 7)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_S); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_S);
            if (ctx_.AF.hi == 0) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_Z); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_Z);
            ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_H); ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_N);
            { int pc = bit_count(ctx_.AF.hi, 8);
                if ((pc == 0) || ((pc % 2) == 0)) ctx_.AF.lo = bit_set(ctx_.AF.lo, FLAG_PV); else ctx_.AF.lo = bit_reset(ctx_.AF.lo, FLAG_PV); }
            break;
        case 0x79: cpu_out(ctx_.BC.lo, ctx_.AF.hi); break;
        case 0x7A: cpu_add16(ctx_.HL.reg, ctx_.SP.reg, 15, true); break;
        case 0x7B: {
            Word nn = read_word(); ctx_.PC += 2;
            ctx_.SP.lo = ctx_.read_memory(nn);
            ctx_.SP.hi = ctx_.read_memory(static_cast<Word>(nn + 1));
            ctx_.opcode_cycle = 20;
        } break;
        case 0x7E: ctx_.interrupt_mode = 2; ctx_.opcode_cycle = 8; break;

        case 0xA0: cpu_ldi(); break;
        case 0xA1: cpu_cpi(); break;
        case 0xA2: cpu_ini(); break;
        case 0xA3: cpu_outi(); break;
        case 0xA8: cpu_ldd(); break;
        case 0xA9: cpu_cpd(); break;
        case 0xAA: cpu_ind(); break;
        case 0xAB: cpu_outd(); break;
        case 0xB0: cpu_ldir(); break;
        case 0xB1: cpu_cpir(); break;
        case 0xB2: cpu_inir(); break;
        case 0xB3: cpu_otir(); break;
        case 0xB8: cpu_lddr(); break;
        case 0xB9: cpu_cpdr(); break;
        case 0xBA: cpu_indr(); break;
        case 0xBB: cpu_otdr(); break;

        default: {
            char buf[255];
            snprintf(buf, sizeof(buf), "Unhandled ED opcode %02x", opcode);
            Logger::instance()->log(buf, true);
            assert(false);
        } break;
    }
}

inline void Z80::execute_ddfdcb(bool is_dd) {
    SignedByte disp = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC));
    log_inst(disp, "DDFDCB disp", false);
    ctx_.PC++;

    Byte opcode = ctx_.read_memory(ctx_.PC);
    log_inst(opcode, "DDFDCB opcode", false);
    ctx_.PC++;

    Z80Register& reg = is_dd ? ctx_.IX : ctx_.IY;

    switch (opcode) {
        case 0x00: cpu_ddfd_rlc(ctx_.BC.hi, reg.reg, disp); break;
        case 0x01: cpu_ddfd_rlc(ctx_.BC.lo, reg.reg, disp); break;
        case 0x02: cpu_ddfd_rlc(ctx_.DE.hi, reg.reg, disp); break;
        case 0x03: cpu_ddfd_rlc(ctx_.DE.lo, reg.reg, disp); break;
        case 0x04: cpu_ddfd_rlc(ctx_.HL.hi, reg.reg, disp); break;
        case 0x05: cpu_ddfd_rlc(ctx_.HL.lo, reg.reg, disp); break;
        case 0x06: cpu_rlc_mem(static_cast<Word>(reg.reg + disp), false); ctx_.opcode_cycle = 23; break;
        case 0x07: cpu_ddfd_rlc(ctx_.AF.hi, reg.reg, disp); break;
        case 0x08: cpu_ddfd_rrc(ctx_.BC.hi, reg.reg, disp); break;
        case 0x09: cpu_ddfd_rrc(ctx_.BC.lo, reg.reg, disp); break;
        case 0x0A: cpu_ddfd_rrc(ctx_.DE.hi, reg.reg, disp); break;
        case 0x0B: cpu_ddfd_rrc(ctx_.DE.lo, reg.reg, disp); break;
        case 0x0C: cpu_ddfd_rrc(ctx_.HL.hi, reg.reg, disp); break;
        case 0x0D: cpu_ddfd_rrc(ctx_.HL.lo, reg.reg, disp); break;
        case 0x0E: cpu_rrc_mem(static_cast<Word>(reg.reg + disp), false); ctx_.opcode_cycle = 23; break;
        case 0x0F: cpu_ddfd_rrc(ctx_.AF.hi, reg.reg, disp); break;

        case 0x10: cpu_ddfd_rl(ctx_.BC.hi, reg.reg, disp); break;
        case 0x11: cpu_ddfd_rl(ctx_.BC.lo, reg.reg, disp); break;
        case 0x12: cpu_ddfd_rl(ctx_.DE.hi, reg.reg, disp); break;
        case 0x13: cpu_ddfd_rl(ctx_.DE.lo, reg.reg, disp); break;
        case 0x14: cpu_ddfd_rl(ctx_.HL.hi, reg.reg, disp); break;
        case 0x15: cpu_ddfd_rl(ctx_.HL.lo, reg.reg, disp); break;
        case 0x16: cpu_rl_mem(static_cast<Word>(reg.reg + disp), false); ctx_.opcode_cycle = 23; break;
        case 0x17: cpu_ddfd_rl(ctx_.AF.hi, reg.reg, disp); break;
        case 0x18: cpu_ddfd_rr(ctx_.BC.hi, reg.reg, disp); break;
        case 0x19: cpu_ddfd_rr(ctx_.BC.lo, reg.reg, disp); break;
        case 0x1A: cpu_ddfd_rr(ctx_.DE.hi, reg.reg, disp); break;
        case 0x1B: cpu_ddfd_rr(ctx_.DE.lo, reg.reg, disp); break;
        case 0x1C: cpu_ddfd_rr(ctx_.HL.hi, reg.reg, disp); break;
        case 0x1D: cpu_ddfd_rr(ctx_.HL.lo, reg.reg, disp); break;
        case 0x1E: cpu_rr_mem(static_cast<Word>(reg.reg + disp), false); ctx_.opcode_cycle = 23; break;
        case 0x1F: cpu_ddfd_rr(ctx_.AF.hi, reg.reg, disp); break;

        case 0x20: cpu_ddfd_sla(ctx_.BC.hi, reg.reg, disp); break;
        case 0x21: cpu_ddfd_sla(ctx_.BC.lo, reg.reg, disp); break;
        case 0x22: cpu_ddfd_sla(ctx_.DE.hi, reg.reg, disp); break;
        case 0x23: cpu_ddfd_sla(ctx_.DE.lo, reg.reg, disp); break;
        case 0x24: cpu_ddfd_sla(ctx_.HL.hi, reg.reg, disp); break;
        case 0x25: cpu_ddfd_sla(ctx_.HL.lo, reg.reg, disp); break;
        case 0x26: cpu_sla_mem(static_cast<Word>(reg.reg + disp)); ctx_.opcode_cycle = 23; break;
        case 0x27: cpu_ddfd_sla(ctx_.AF.hi, reg.reg, disp); break;
        case 0x28: cpu_ddfd_sra(ctx_.BC.hi, reg.reg, disp); break;
        case 0x29: cpu_ddfd_sra(ctx_.BC.lo, reg.reg, disp); break;
        case 0x2A: cpu_ddfd_sra(ctx_.DE.hi, reg.reg, disp); break;
        case 0x2B: cpu_ddfd_sra(ctx_.DE.lo, reg.reg, disp); break;
        case 0x2C: cpu_ddfd_sra(ctx_.HL.hi, reg.reg, disp); break;
        case 0x2D: cpu_ddfd_sra(ctx_.HL.lo, reg.reg, disp); break;
        case 0x2E: cpu_sra_mem(static_cast<Word>(reg.reg + disp)); ctx_.opcode_cycle = 23; break;
        case 0x2F: cpu_ddfd_sra(ctx_.AF.hi, reg.reg, disp); break;

        case 0x30: cpu_ddfd_sll(ctx_.BC.hi, reg.reg, disp); break;
        case 0x31: cpu_ddfd_sll(ctx_.BC.lo, reg.reg, disp); break;
        case 0x32: cpu_ddfd_sll(ctx_.DE.hi, reg.reg, disp); break;
        case 0x33: cpu_ddfd_sll(ctx_.DE.lo, reg.reg, disp); break;
        case 0x34: cpu_ddfd_sll(ctx_.HL.hi, reg.reg, disp); break;
        case 0x35: cpu_ddfd_sll(ctx_.HL.lo, reg.reg, disp); break;
        case 0x36: cpu_sll_mem(static_cast<Word>(reg.reg + disp)); ctx_.opcode_cycle = 23; break;
        case 0x37: cpu_ddfd_sll(ctx_.AF.hi, reg.reg, disp); break;
        case 0x38: cpu_ddfd_srl(ctx_.BC.hi, reg.reg, disp); break;
        case 0x39: cpu_ddfd_srl(ctx_.BC.lo, reg.reg, disp); break;
        case 0x3A: cpu_ddfd_srl(ctx_.DE.hi, reg.reg, disp); break;
        case 0x3B: cpu_ddfd_srl(ctx_.DE.lo, reg.reg, disp); break;
        case 0x3C: cpu_ddfd_srl(ctx_.HL.hi, reg.reg, disp); break;
        case 0x3D: cpu_ddfd_srl(ctx_.HL.lo, reg.reg, disp); break;
        case 0x3E: cpu_srl_mem(static_cast<Word>(reg.reg + disp)); ctx_.opcode_cycle = 23; break;
        case 0x3F: cpu_ddfd_srl(ctx_.AF.hi, reg.reg, disp); break;

        case 0x40: cpu_ddfd_bit(ctx_.BC.hi, 0, reg.reg, disp); break;
        case 0x41: cpu_ddfd_bit(ctx_.BC.lo, 0, reg.reg, disp); break;
        case 0x42: cpu_ddfd_bit(ctx_.DE.hi, 0, reg.reg, disp); break;
        case 0x43: cpu_ddfd_bit(ctx_.DE.lo, 0, reg.reg, disp); break;
        case 0x44: cpu_ddfd_bit(ctx_.HL.hi, 0, reg.reg, disp); break;
        case 0x45: cpu_ddfd_bit(ctx_.HL.lo, 0, reg.reg, disp); break;
        case 0x46: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 0, 20); break;
        case 0x47: cpu_ddfd_bit(ctx_.AF.hi, 0, reg.reg, disp); break;
        case 0x48: cpu_ddfd_bit(ctx_.BC.hi, 1, reg.reg, disp); break;
        case 0x49: cpu_ddfd_bit(ctx_.BC.lo, 1, reg.reg, disp); break;
        case 0x4A: cpu_ddfd_bit(ctx_.DE.hi, 1, reg.reg, disp); break;
        case 0x4B: cpu_ddfd_bit(ctx_.DE.lo, 1, reg.reg, disp); break;
        case 0x4C: cpu_ddfd_bit(ctx_.HL.hi, 1, reg.reg, disp); break;
        case 0x4D: cpu_ddfd_bit(ctx_.HL.lo, 1, reg.reg, disp); break;
        case 0x4E: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 1, 20); break;
        case 0x4F: cpu_ddfd_bit(ctx_.AF.hi, 1, reg.reg, disp); break;
        case 0x50: cpu_ddfd_bit(ctx_.BC.hi, 2, reg.reg, disp); break;
        case 0x51: cpu_ddfd_bit(ctx_.BC.lo, 2, reg.reg, disp); break;
        case 0x52: cpu_ddfd_bit(ctx_.DE.hi, 2, reg.reg, disp); break;
        case 0x53: cpu_ddfd_bit(ctx_.DE.lo, 2, reg.reg, disp); break;
        case 0x54: cpu_ddfd_bit(ctx_.HL.hi, 2, reg.reg, disp); break;
        case 0x55: cpu_ddfd_bit(ctx_.HL.lo, 2, reg.reg, disp); break;
        case 0x56: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 2, 20); break;
        case 0x57: cpu_ddfd_bit(ctx_.AF.hi, 2, reg.reg, disp); break;
        case 0x58: cpu_ddfd_bit(ctx_.BC.hi, 3, reg.reg, disp); break;
        case 0x59: cpu_ddfd_bit(ctx_.BC.lo, 3, reg.reg, disp); break;
        case 0x5A: cpu_ddfd_bit(ctx_.DE.hi, 3, reg.reg, disp); break;
        case 0x5B: cpu_ddfd_bit(ctx_.DE.lo, 3, reg.reg, disp); break;
        case 0x5C: cpu_ddfd_bit(ctx_.HL.hi, 3, reg.reg, disp); break;
        case 0x5D: cpu_ddfd_bit(ctx_.HL.lo, 3, reg.reg, disp); break;
        case 0x5E: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 3, 20); break;
        case 0x5F: cpu_ddfd_bit(ctx_.AF.hi, 3, reg.reg, disp); break;
        case 0x60: cpu_ddfd_bit(ctx_.BC.hi, 4, reg.reg, disp); break;
        case 0x61: cpu_ddfd_bit(ctx_.BC.lo, 4, reg.reg, disp); break;
        case 0x62: cpu_ddfd_bit(ctx_.DE.hi, 4, reg.reg, disp); break;
        case 0x63: cpu_ddfd_bit(ctx_.DE.lo, 4, reg.reg, disp); break;
        case 0x64: cpu_ddfd_bit(ctx_.HL.hi, 4, reg.reg, disp); break;
        case 0x65: cpu_ddfd_bit(ctx_.HL.lo, 4, reg.reg, disp); break;
        case 0x66: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 4, 20); break;
        case 0x67: cpu_ddfd_bit(ctx_.AF.hi, 4, reg.reg, disp); break;
        case 0x68: cpu_ddfd_bit(ctx_.BC.hi, 5, reg.reg, disp); break;
        case 0x69: cpu_ddfd_bit(ctx_.BC.lo, 5, reg.reg, disp); break;
        case 0x6A: cpu_ddfd_bit(ctx_.DE.hi, 5, reg.reg, disp); break;
        case 0x6B: cpu_ddfd_bit(ctx_.DE.lo, 5, reg.reg, disp); break;
        case 0x6C: cpu_ddfd_bit(ctx_.HL.hi, 5, reg.reg, disp); break;
        case 0x6D: cpu_ddfd_bit(ctx_.HL.lo, 5, reg.reg, disp); break;
        case 0x6E: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 5, 20); break;
        case 0x6F: cpu_ddfd_bit(ctx_.AF.hi, 5, reg.reg, disp); break;
        case 0x70: cpu_ddfd_bit(ctx_.BC.hi, 6, reg.reg, disp); break;
        case 0x71: cpu_ddfd_bit(ctx_.BC.lo, 6, reg.reg, disp); break;
        case 0x72: cpu_ddfd_bit(ctx_.DE.hi, 6, reg.reg, disp); break;
        case 0x73: cpu_ddfd_bit(ctx_.DE.lo, 6, reg.reg, disp); break;
        case 0x74: cpu_ddfd_bit(ctx_.HL.hi, 6, reg.reg, disp); break;
        case 0x75: cpu_ddfd_bit(ctx_.HL.lo, 6, reg.reg, disp); break;
        case 0x76: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 6, 20); break;
        case 0x77: cpu_ddfd_bit(ctx_.AF.hi, 6, reg.reg, disp); break;
        case 0x78: cpu_ddfd_bit(ctx_.BC.hi, 7, reg.reg, disp); break;
        case 0x79: cpu_ddfd_bit(ctx_.BC.lo, 7, reg.reg, disp); break;
        case 0x7A: cpu_ddfd_bit(ctx_.DE.hi, 7, reg.reg, disp); break;
        case 0x7B: cpu_ddfd_bit(ctx_.DE.lo, 7, reg.reg, disp); break;
        case 0x7C: cpu_ddfd_bit(ctx_.HL.hi, 7, reg.reg, disp); break;
        case 0x7D: cpu_ddfd_bit(ctx_.HL.lo, 7, reg.reg, disp); break;
        case 0x7E: cpu_bit(ctx_.read_memory(static_cast<Word>(reg.reg + disp)), 7, 20); break;
        case 0x7F: cpu_ddfd_bit(ctx_.AF.hi, 7, reg.reg, disp); break;

        case 0x80: cpu_ddfd_res(ctx_.BC.hi, 0, reg.reg, disp); break;
        case 0x81: cpu_ddfd_res(ctx_.BC.lo, 0, reg.reg, disp); break;
        case 0x82: cpu_ddfd_res(ctx_.DE.hi, 0, reg.reg, disp); break;
        case 0x83: cpu_ddfd_res(ctx_.DE.lo, 0, reg.reg, disp); break;
        case 0x84: cpu_ddfd_res(ctx_.HL.hi, 0, reg.reg, disp); break;
        case 0x85: cpu_ddfd_res(ctx_.HL.lo, 0, reg.reg, disp); break;
        case 0x86: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 0);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0x87: cpu_ddfd_res(ctx_.AF.hi, 0, reg.reg, disp); break;
        case 0x88: cpu_ddfd_res(ctx_.BC.hi, 1, reg.reg, disp); break;
        case 0x89: cpu_ddfd_res(ctx_.BC.lo, 1, reg.reg, disp); break;
        case 0x8A: cpu_ddfd_res(ctx_.DE.hi, 1, reg.reg, disp); break;
        case 0x8B: cpu_ddfd_res(ctx_.DE.lo, 1, reg.reg, disp); break;
        case 0x8C: cpu_ddfd_res(ctx_.HL.hi, 1, reg.reg, disp); break;
        case 0x8D: cpu_ddfd_res(ctx_.HL.lo, 1, reg.reg, disp); break;
        case 0x8E: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 1);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0x8F: cpu_ddfd_res(ctx_.AF.hi, 1, reg.reg, disp); break;
        case 0x90: cpu_ddfd_res(ctx_.BC.hi, 2, reg.reg, disp); break;
        case 0x91: cpu_ddfd_res(ctx_.BC.lo, 2, reg.reg, disp); break;
        case 0x92: cpu_ddfd_res(ctx_.DE.hi, 2, reg.reg, disp); break;
        case 0x93: cpu_ddfd_res(ctx_.DE.lo, 2, reg.reg, disp); break;
        case 0x94: cpu_ddfd_res(ctx_.HL.hi, 2, reg.reg, disp); break;
        case 0x95: cpu_ddfd_res(ctx_.HL.lo, 2, reg.reg, disp); break;
        case 0x96: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 2);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0x97: cpu_ddfd_res(ctx_.AF.hi, 2, reg.reg, disp); break;
        case 0x98: cpu_ddfd_res(ctx_.BC.hi, 3, reg.reg, disp); break;
        case 0x99: cpu_ddfd_res(ctx_.BC.lo, 3, reg.reg, disp); break;
        case 0x9A: cpu_ddfd_res(ctx_.DE.hi, 3, reg.reg, disp); break;
        case 0x9B: cpu_ddfd_res(ctx_.DE.lo, 3, reg.reg, disp); break;
        case 0x9C: cpu_ddfd_res(ctx_.HL.hi, 3, reg.reg, disp); break;
        case 0x9D: cpu_ddfd_res(ctx_.HL.lo, 3, reg.reg, disp); break;
        case 0x9E: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 3);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0x9F: cpu_ddfd_res(ctx_.AF.hi, 3, reg.reg, disp); break;
        case 0xA0: cpu_ddfd_res(ctx_.BC.hi, 4, reg.reg, disp); break;
        case 0xA1: cpu_ddfd_res(ctx_.BC.lo, 4, reg.reg, disp); break;
        case 0xA2: cpu_ddfd_res(ctx_.DE.hi, 4, reg.reg, disp); break;
        case 0xA3: cpu_ddfd_res(ctx_.DE.lo, 4, reg.reg, disp); break;
        case 0xA4: cpu_ddfd_res(ctx_.HL.hi, 4, reg.reg, disp); break;
        case 0xA5: cpu_ddfd_res(ctx_.HL.lo, 4, reg.reg, disp); break;
        case 0xA6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 4);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xA7: cpu_ddfd_res(ctx_.AF.hi, 4, reg.reg, disp); break;
        case 0xA8: cpu_ddfd_res(ctx_.BC.hi, 5, reg.reg, disp); break;
        case 0xA9: cpu_ddfd_res(ctx_.BC.lo, 5, reg.reg, disp); break;
        case 0xAA: cpu_ddfd_res(ctx_.DE.hi, 5, reg.reg, disp); break;
        case 0xAB: cpu_ddfd_res(ctx_.DE.lo, 5, reg.reg, disp); break;
        case 0xAC: cpu_ddfd_res(ctx_.HL.hi, 5, reg.reg, disp); break;
        case 0xAD: cpu_ddfd_res(ctx_.HL.lo, 5, reg.reg, disp); break;
        case 0xAE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 5);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xAF: cpu_ddfd_res(ctx_.AF.hi, 5, reg.reg, disp); break;
        case 0xB0: cpu_ddfd_res(ctx_.BC.hi, 6, reg.reg, disp); break;
        case 0xB1: cpu_ddfd_res(ctx_.BC.lo, 6, reg.reg, disp); break;
        case 0xB2: cpu_ddfd_res(ctx_.DE.hi, 6, reg.reg, disp); break;
        case 0xB3: cpu_ddfd_res(ctx_.DE.lo, 6, reg.reg, disp); break;
        case 0xB4: cpu_ddfd_res(ctx_.HL.hi, 6, reg.reg, disp); break;
        case 0xB5: cpu_ddfd_res(ctx_.HL.lo, 6, reg.reg, disp); break;
        case 0xB6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 6);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xB7: cpu_ddfd_res(ctx_.AF.hi, 6, reg.reg, disp); break;
        case 0xB8: cpu_ddfd_res(ctx_.BC.hi, 7, reg.reg, disp); break;
        case 0xB9: cpu_ddfd_res(ctx_.BC.lo, 7, reg.reg, disp); break;
        case 0xBA: cpu_ddfd_res(ctx_.DE.hi, 7, reg.reg, disp); break;
        case 0xBB: cpu_ddfd_res(ctx_.DE.lo, 7, reg.reg, disp); break;
        case 0xBC: cpu_ddfd_res(ctx_.HL.hi, 7, reg.reg, disp); break;
        case 0xBD: cpu_ddfd_res(ctx_.HL.lo, 7, reg.reg, disp); break;
        case 0xBE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_reset(val, 7);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xBF: cpu_ddfd_res(ctx_.AF.hi, 7, reg.reg, disp); break;

        case 0xC0: cpu_ddfd_set(ctx_.BC.hi, 0, reg.reg, disp); break;
        case 0xC1: cpu_ddfd_set(ctx_.BC.lo, 0, reg.reg, disp); break;
        case 0xC2: cpu_ddfd_set(ctx_.DE.hi, 0, reg.reg, disp); break;
        case 0xC3: cpu_ddfd_set(ctx_.DE.lo, 0, reg.reg, disp); break;
        case 0xC4: cpu_ddfd_set(ctx_.HL.hi, 0, reg.reg, disp); break;
        case 0xC5: cpu_ddfd_set(ctx_.HL.lo, 0, reg.reg, disp); break;
        case 0xC6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 0);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xC7: cpu_ddfd_set(ctx_.AF.hi, 0, reg.reg, disp); break;
        case 0xC8: cpu_ddfd_set(ctx_.BC.hi, 1, reg.reg, disp); break;
        case 0xC9: cpu_ddfd_set(ctx_.BC.lo, 1, reg.reg, disp); break;
        case 0xCA: cpu_ddfd_set(ctx_.DE.hi, 1, reg.reg, disp); break;
        case 0xCB: cpu_ddfd_set(ctx_.DE.lo, 1, reg.reg, disp); break;
        case 0xCC: cpu_ddfd_set(ctx_.HL.hi, 1, reg.reg, disp); break;
        case 0xCD: cpu_ddfd_set(ctx_.HL.lo, 1, reg.reg, disp); break;
        case 0xCE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 1);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xCF: cpu_ddfd_set(ctx_.AF.hi, 1, reg.reg, disp); break;
        case 0xD0: cpu_ddfd_set(ctx_.BC.hi, 2, reg.reg, disp); break;
        case 0xD1: cpu_ddfd_set(ctx_.BC.lo, 2, reg.reg, disp); break;
        case 0xD2: cpu_ddfd_set(ctx_.DE.hi, 2, reg.reg, disp); break;
        case 0xD3: cpu_ddfd_set(ctx_.DE.lo, 2, reg.reg, disp); break;
        case 0xD4: cpu_ddfd_set(ctx_.HL.hi, 2, reg.reg, disp); break;
        case 0xD5: cpu_ddfd_set(ctx_.HL.lo, 2, reg.reg, disp); break;
        case 0xD6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 2);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xD7: cpu_ddfd_set(ctx_.AF.hi, 2, reg.reg, disp); break;
        case 0xD8: cpu_ddfd_set(ctx_.BC.hi, 3, reg.reg, disp); break;
        case 0xD9: cpu_ddfd_set(ctx_.BC.lo, 3, reg.reg, disp); break;
        case 0xDA: cpu_ddfd_set(ctx_.DE.hi, 3, reg.reg, disp); break;
        case 0xDB: cpu_ddfd_set(ctx_.DE.lo, 3, reg.reg, disp); break;
        case 0xDC: cpu_ddfd_set(ctx_.HL.hi, 3, reg.reg, disp); break;
        case 0xDD: cpu_ddfd_set(ctx_.HL.lo, 3, reg.reg, disp); break;
        case 0xDE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 3);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xDF: cpu_ddfd_set(ctx_.AF.hi, 3, reg.reg, disp); break;
        case 0xE0: cpu_ddfd_set(ctx_.BC.hi, 4, reg.reg, disp); break;
        case 0xE1: cpu_ddfd_set(ctx_.BC.lo, 4, reg.reg, disp); break;
        case 0xE2: cpu_ddfd_set(ctx_.DE.hi, 4, reg.reg, disp); break;
        case 0xE3: cpu_ddfd_set(ctx_.DE.lo, 4, reg.reg, disp); break;
        case 0xE4: cpu_ddfd_set(ctx_.HL.hi, 4, reg.reg, disp); break;
        case 0xE5: cpu_ddfd_set(ctx_.HL.lo, 4, reg.reg, disp); break;
        case 0xE6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 4);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xE7: cpu_ddfd_set(ctx_.AF.hi, 4, reg.reg, disp); break;
        case 0xE8: cpu_ddfd_set(ctx_.BC.hi, 5, reg.reg, disp); break;
        case 0xE9: cpu_ddfd_set(ctx_.BC.lo, 5, reg.reg, disp); break;
        case 0xEA: cpu_ddfd_set(ctx_.DE.hi, 5, reg.reg, disp); break;
        case 0xEB: cpu_ddfd_set(ctx_.DE.lo, 5, reg.reg, disp); break;
        case 0xEC: cpu_ddfd_set(ctx_.HL.hi, 5, reg.reg, disp); break;
        case 0xED: cpu_ddfd_set(ctx_.HL.lo, 5, reg.reg, disp); break;
        case 0xEE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 5);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xEF: cpu_ddfd_set(ctx_.AF.hi, 5, reg.reg, disp); break;
        case 0xF0: cpu_ddfd_set(ctx_.BC.hi, 6, reg.reg, disp); break;
        case 0xF1: cpu_ddfd_set(ctx_.BC.lo, 6, reg.reg, disp); break;
        case 0xF2: cpu_ddfd_set(ctx_.DE.hi, 6, reg.reg, disp); break;
        case 0xF3: cpu_ddfd_set(ctx_.DE.lo, 6, reg.reg, disp); break;
        case 0xF4: cpu_ddfd_set(ctx_.HL.hi, 6, reg.reg, disp); break;
        case 0xF5: cpu_ddfd_set(ctx_.HL.lo, 6, reg.reg, disp); break;
        case 0xF6: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 6);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xF7: cpu_ddfd_set(ctx_.AF.hi, 6, reg.reg, disp); break;
        case 0xF8: cpu_ddfd_set(ctx_.BC.hi, 7, reg.reg, disp); break;
        case 0xF9: cpu_ddfd_set(ctx_.BC.lo, 7, reg.reg, disp); break;
        case 0xFA: cpu_ddfd_set(ctx_.DE.hi, 7, reg.reg, disp); break;
        case 0xFB: cpu_ddfd_set(ctx_.DE.lo, 7, reg.reg, disp); break;
        case 0xFC: cpu_ddfd_set(ctx_.HL.hi, 7, reg.reg, disp); break;
        case 0xFD: cpu_ddfd_set(ctx_.HL.lo, 7, reg.reg, disp); break;
        case 0xFE: {
            Word addr = static_cast<Word>(reg.reg + disp);
            Byte val = ctx_.read_memory(addr);
            val = bit_set(val, 7);
            ctx_.write_memory(addr, val);
            ctx_.opcode_cycle = 23;
        } break;
        case 0xFF: cpu_ddfd_set(ctx_.AF.hi, 7, reg.reg, disp); break;

        default: {
            char buf[255];
            snprintf(buf, sizeof(buf), "Unhandled DDFDCB opcode %02x", opcode);
            Logger::instance()->log(buf, true);
            assert(false);
        } break;
    }
}

inline void Z80::execute_ddfd(bool is_dd) {
    increment_R();
    Byte opcode = ctx_.read_memory(ctx_.PC);
    log_inst(opcode, is_dd ? "DD" : "FD", false);
    ctx_.PC++;

    Z80Register& ixiy = is_dd ? ctx_.IX : ctx_.IY;

    switch (opcode) {
        case 0xE1: ixiy.reg = pop_stack(); ctx_.opcode_cycle = 14; break;
        case 0xE5: push_stack(ixiy.reg); ctx_.opcode_cycle = 15; break;
        case 0x21: cpu_load16(ixiy.reg); ctx_.opcode_cycle = 14; break;
        case 0xCB: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; execute_ddfdcb(is_dd); } break;
        case 0x2A: ctx_.opcode_cycle = 20; { Word n = read_word(); ctx_.PC += 2; ixiy.lo = ctx_.read_memory(n); ixiy.hi = ctx_.read_memory(static_cast<Word>(n + 1)); } break;
        case 0x26: cpu_load8_imm(ixiy.hi); ctx_.opcode_cycle = 11; break;
        case 0x2E: cpu_load8_imm(ixiy.lo); ctx_.opcode_cycle = 11; break;
        case 0x22: ctx_.opcode_cycle = 20; { Word n = read_word(); ctx_.PC += 2; ctx_.write_memory(n, static_cast<Byte>(ixiy.reg & 0xFF)); ctx_.write_memory(static_cast<Word>(n + 1), static_cast<Byte>(ixiy.reg >> 8)); } break;

        case 0x09: cpu_add16(ixiy.reg, ctx_.BC.reg, 15, false); break;
        case 0x19: cpu_add16(ixiy.reg, ctx_.DE.reg, 15, false); break;
        case 0x29: cpu_add16(ixiy.reg, ixiy.reg, 15, false); break;
        case 0x39: cpu_add16(ixiy.reg, ctx_.SP.reg, 15, false); break;

        case 0x46: cpu_load8_ixiy(ctx_.BC.hi, ixiy); break;
        case 0x4E: cpu_load8_ixiy(ctx_.BC.lo, ixiy); break;
        case 0x56: cpu_load8_ixiy(ctx_.DE.hi, ixiy); break;
        case 0x5E: cpu_load8_ixiy(ctx_.DE.lo, ixiy); break;
        case 0x66: cpu_load8_ixiy(ctx_.HL.hi, ixiy); break;
        case 0x6E: cpu_load8_ixiy(ctx_.HL.lo, ixiy); break;
        case 0x7E: cpu_load8_ixiy(ctx_.AF.hi, ixiy); break;

        case 0x70: cpu_load8_mem_ixiy(ctx_.BC.hi, ixiy); break;
        case 0x71: cpu_load8_mem_ixiy(ctx_.BC.lo, ixiy); break;
        case 0x72: cpu_load8_mem_ixiy(ctx_.DE.hi, ixiy); break;
        case 0x73: cpu_load8_mem_ixiy(ctx_.DE.lo, ixiy); break;
        case 0x74: cpu_load8_mem_ixiy(ctx_.HL.hi, ixiy); break;
        case 0x75: cpu_load8_mem_ixiy(ctx_.HL.lo, ixiy); break;
        case 0x77: cpu_load8_mem_ixiy(ctx_.AF.hi, ixiy); break;

        case 0x86: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_add8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false, false); } break;
        case 0x8E: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_add8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false, true); } break;
        case 0x34: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; cpu_inc8_mem(get_ixiy_addr(ixiy.reg), 23); } break;
        case 0x35: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; cpu_dec8_mem(get_ixiy_addr(ixiy.reg), 23); } break;
        case 0x96: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_sub8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false, false); } break;
        case 0x9E: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_sub8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false, true); } break;
        case 0xA6: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_and8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false); } break;
        case 0xAE: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_xor8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false); } break;
        case 0xB6: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_or8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false); } break;
        case 0xBE: { SignedByte d = static_cast<SignedByte>(ctx_.read_memory(ctx_.PC)); ctx_.PC++; Word addr = get_ixiy_addr(ixiy.reg); cpu_cp8(ctx_.AF.hi, ctx_.read_memory(addr), 19, false); } break;

        case 0x23: cpu_inc16(ixiy.reg, 10); break;
        case 0x2B: cpu_dec16(ixiy.reg, 10); break;
        case 0x24: cpu_inc8(ixiy.hi, 10); break;
        case 0x25: cpu_dec8(ixiy.hi, 10); break;
        case 0x2C: cpu_inc8(ixiy.lo, 10); break;
        case 0x2D: cpu_dec8(ixiy.lo, 10); break;

        case 0x44: cpu_load8_reg(ctx_.BC.hi, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x45: cpu_load8_reg(ctx_.BC.hi, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x4C: cpu_load8_reg(ctx_.BC.lo, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x4D: cpu_load8_reg(ctx_.BC.lo, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x54: cpu_load8_reg(ctx_.DE.hi, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x55: cpu_load8_reg(ctx_.DE.hi, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x5C: cpu_load8_reg(ctx_.DE.lo, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x5D: cpu_load8_reg(ctx_.DE.lo, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x64: cpu_load8_reg(ixiy.hi, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x65: cpu_load8_reg(ixiy.hi, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x6C: cpu_load8_reg(ixiy.lo, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x6D: cpu_load8_reg(ixiy.lo, ixiy.lo); ctx_.opcode_cycle = 8; break;
        case 0x7C: cpu_load8_reg(ctx_.AF.hi, ixiy.hi); ctx_.opcode_cycle = 8; break;
        case 0x7D: cpu_load8_reg(ctx_.AF.hi, ixiy.lo); ctx_.opcode_cycle = 8; break;

        case 0x84: cpu_add8(ctx_.AF.hi, ixiy.hi, 8, false, false); break;
        case 0x85: cpu_add8(ctx_.AF.hi, ixiy.lo, 8, false, false); break;
        case 0x8C: cpu_add8(ctx_.AF.hi, ixiy.hi, 8, false, true); break;
        case 0x8D: cpu_add8(ctx_.AF.hi, ixiy.lo, 8, false, true); break;
        case 0x94: cpu_sub8(ctx_.AF.hi, ixiy.hi, 8, false, false); break;
        case 0x95: cpu_sub8(ctx_.AF.hi, ixiy.lo, 8, false, false); break;
        case 0x9C: cpu_sub8(ctx_.AF.hi, ixiy.hi, 8, false, true); break;
        case 0x9D: cpu_sub8(ctx_.AF.hi, ixiy.lo, 8, false, true); break;
        case 0xA4: cpu_and8(ctx_.AF.hi, ixiy.hi, 8, false); break;
        case 0xA5: cpu_and8(ctx_.AF.hi, ixiy.lo, 8, false); break;
        case 0xAC: cpu_xor8(ctx_.AF.hi, ixiy.hi, 8, false); break;
        case 0xAD: cpu_xor8(ctx_.AF.hi, ixiy.lo, 8, false); break;
        case 0xB4: cpu_or8(ctx_.AF.hi, ixiy.hi, 8, false); break;
        case 0xB5: cpu_or8(ctx_.AF.hi, ixiy.lo, 8, false); break;
        case 0xBC: cpu_cp8(ctx_.AF.hi, ixiy.hi, 8, false); break;
        case 0xBD: cpu_cp8(ctx_.AF.hi, ixiy.lo, 8, false); break;

        case 0x40: cpu_load8_reg(ctx_.BC.hi, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x41: cpu_load8_reg(ctx_.BC.hi, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x42: cpu_load8_reg(ctx_.BC.hi, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x43: cpu_load8_reg(ctx_.BC.hi, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x47: cpu_load8_reg(ctx_.BC.hi, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x48: cpu_load8_reg(ctx_.BC.lo, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x49: cpu_load8_reg(ctx_.BC.lo, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x4A: cpu_load8_reg(ctx_.BC.lo, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x4B: cpu_load8_reg(ctx_.BC.lo, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x4F: cpu_load8_reg(ctx_.BC.lo, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x50: cpu_load8_reg(ctx_.DE.hi, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x51: cpu_load8_reg(ctx_.DE.hi, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x52: cpu_load8_reg(ctx_.DE.hi, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x53: cpu_load8_reg(ctx_.DE.hi, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x57: cpu_load8_reg(ctx_.DE.hi, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x58: cpu_load8_reg(ctx_.DE.lo, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x59: cpu_load8_reg(ctx_.DE.lo, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x5A: cpu_load8_reg(ctx_.DE.lo, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x5B: cpu_load8_reg(ctx_.DE.lo, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x5F: cpu_load8_reg(ctx_.DE.lo, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x60: cpu_load8_reg(ixiy.hi, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x61: cpu_load8_reg(ixiy.hi, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x62: cpu_load8_reg(ixiy.hi, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x63: cpu_load8_reg(ixiy.hi, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x67: cpu_load8_reg(ixiy.hi, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x68: cpu_load8_reg(ixiy.lo, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x69: cpu_load8_reg(ixiy.lo, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x6A: cpu_load8_reg(ixiy.lo, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x6B: cpu_load8_reg(ixiy.lo, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x6F: cpu_load8_reg(ixiy.lo, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;
        case 0x78: cpu_load8_reg(ctx_.AF.hi, ctx_.BC.hi); ctx_.opcode_cycle = 8; break;
        case 0x79: cpu_load8_reg(ctx_.AF.hi, ctx_.BC.lo); ctx_.opcode_cycle = 8; break;
        case 0x7A: cpu_load8_reg(ctx_.AF.hi, ctx_.DE.hi); ctx_.opcode_cycle = 8; break;
        case 0x7B: cpu_load8_reg(ctx_.AF.hi, ctx_.DE.lo); ctx_.opcode_cycle = 8; break;
        case 0x7F: cpu_load8_reg(ctx_.AF.hi, ctx_.AF.hi); ctx_.opcode_cycle = 8; break;

        case 0x36: {
            ctx_.opcode_cycle = 19;
            Word addr = get_ixiy_addr(ixiy.reg);
            Byte n = ctx_.read_memory(ctx_.PC); ctx_.PC++;
            ctx_.write_memory(addr, n);
        } break;

        case 0xE3: {
            Byte nhi = ctx_.read_memory(ctx_.SP.reg + 1);
            Byte nlo = ctx_.read_memory(ctx_.SP.reg);
            Byte h = ixiy.hi, l = ixiy.lo;
            ixiy.hi = nhi; ixiy.lo = nlo;
            ctx_.write_memory(static_cast<Word>(ctx_.SP.reg + 1), h);
            ctx_.write_memory(ctx_.SP.reg, l);
            ctx_.opcode_cycle = 23;
        } break;

        case 0xE9: ctx_.opcode_cycle = 8; ctx_.PC = ixiy.reg; break;
        case 0xF9: ctx_.opcode_cycle = 10; ctx_.SP.reg = ixiy.reg; break;

        default: {
            // Unhandled by DD/FD — execute as standard opcode.
            // Undo the R increment from execute_ddfd's top since execute_opcode will do its own.
            if ((ctx_.R & 0x7F) == 0)
                ctx_.R = (ctx_.R & 0x80) | 0x7F;
            else
                ctx_.R--;
            execute_opcode(opcode);
        } break;
    }
}
