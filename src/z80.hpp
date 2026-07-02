#pragma once

#include "types.hpp"
#include "bit_utils.hpp"
#include <functional>

static constexpr int FLAG_C = 0;
static constexpr int FLAG_N = 1;
static constexpr int FLAG_PV = 2;
static constexpr int FLAG_H = 4;
static constexpr int FLAG_Z = 6;
static constexpr int FLAG_S = 7;

union Z80Register {
    Word reg;
    struct {
        Byte lo;
        Byte hi;
    };
};

struct Z80Context {
    Z80Register AF;
    Z80Register BC;
    Z80Register DE;
    Z80Register HL;
    Z80Register AF_prime;
    Z80Register BC_prime;
    Z80Register DE_prime;
    Z80Register HL_prime;
    Z80Register SP;
    Z80Register IX;
    Z80Register IY;
    Byte I{0};
    Byte R{0};
    Word PC{0};
    Word PC_start{0};
    Byte cartridge_rom[0x100000]{};
    Byte internal_ram[0x10000]{};
    Byte opcode_cycle{0};

    std::function<Byte(Word)> read_memory;
    std::function<void(Word, Byte)> write_memory;
    std::function<Byte(Byte)> read_io;
    std::function<void(Byte, Byte)> write_io;

    bool halted{false};
    bool IFF1{false};
    bool IFF2{false};
    bool EI_pending{false};
    int interrupt_mode{1};
    bool NMI{false};
    bool NMI_servicing{false};
};

class Z80 {
public:
    Z80();
    ~Z80();

    int execute_next_opcode();
    void push_stack(Word address);
    void increment_R();

    Z80Context* context() { return &ctx_; }

private:
    void execute_opcode(Byte opcode);
    Word read_word();

    Word pop_stack();
    void log_inst(Byte opcode, const char* subset, bool show_mnemonic);

    // Inline CPU operations
    void cpu_neg();
    void cpu_load8_imm(Byte& reg);
    void cpu_load8_reg(Byte& reg, Byte value);
    void cpu_load8_mem(Byte& reg, Word addr);
    void cpu_load16(Word& reg);
    void cpu_add8(Byte& reg, Byte val, int cycles, bool immediate, bool with_carry);
    void cpu_sub8(Byte& reg, Byte val, int cycles, bool immediate, bool with_carry);
    void cpu_and8(Byte& reg, Byte val, int cycles, bool immediate);
    void cpu_or8(Byte& reg, Byte val, int cycles, bool immediate);
    void cpu_xor8(Byte& reg, Byte val, int cycles, bool immediate);
    void cpu_cp8(Byte reg, Byte val, int cycles, bool immediate);
    void cpu_inc8(Byte& reg, int cycles);
    void cpu_dec8(Byte& reg, int cycles);
    void cpu_inc8_mem(Word addr, int cycles);
    void cpu_dec8_mem(Word addr, int cycles);
    void cpu_load_nnn(Word reg);

    void cpu_dec16(Word& reg, int cycles);
    void cpu_inc16(Word& reg, int cycles);
    void cpu_add16(Word& reg, Word val, int cycles, bool with_carry);
    void cpu_sub16(Word& reg, Word val, int cycles, bool with_carry);

    void cpu_jump(bool cond, int flag, bool expected);
    void cpu_jr(bool cond, int flag, bool expected);
    void cpu_call(bool cond, int flag, bool expected);
    void cpu_ret(bool cond, int flag, bool expected);
    void cpu_rst(Byte n);

    void cpu_rlc(Byte& reg, bool is_a);
    void cpu_rlc_mem(Word addr, bool is_a);
    void cpu_rrc(Byte& reg, bool is_a);
    void cpu_rrc_mem(Word addr, bool is_a);
    void cpu_ddfd_rlc(Byte& reg, Word& ixiy, SignedByte& disp);
    void cpu_ddfd_rrc(Byte& reg, Word& ixiy, SignedByte& disp);

    void cpu_daa();

    void cpu_rl(Byte& reg, bool is_a);
    void cpu_rl_mem(Word addr, bool is_a);
    void cpu_rr(Byte& reg, bool is_a);
    void cpu_rr_mem(Word addr, bool is_a);
    void cpu_ddfd_rl(Byte& reg, Word& ixiy, SignedByte& disp);
    void cpu_ddfd_rr(Byte& reg, Word& ixiy, SignedByte& disp);

    void cpu_rld();
    void cpu_rrd();

    void cpu_sla(Byte& reg);
    void cpu_sla_mem(Word addr);
    void cpu_sra(Byte& reg);
    void cpu_sra_mem(Word addr);
    void cpu_srl(Byte& reg);
    void cpu_srl_mem(Word addr);
    void cpu_sll(Byte& reg);
    void cpu_sll_mem(Word addr);

    void cpu_ddfd_sla(Byte& reg, Word& ixiy, SignedByte& disp);
    void cpu_ddfd_sra(Byte& reg, Word& ixiy, SignedByte& disp);
    void cpu_ddfd_srl(Byte& reg, Word& ixiy, SignedByte& disp);
    void cpu_ddfd_sll(Byte& reg, Word& ixiy, SignedByte& disp);

    void cpu_bit(Byte reg, int bit, int cycles);
    void cpu_ddfd_bit(Byte& reg, int bit, Word& ixiy, SignedByte& disp);
    void cpu_set(Byte& reg, int bit);
    void cpu_ddfd_set(Byte& reg, int bit, Word& ixiy, SignedByte& disp);
    void cpu_res(Byte& reg, int bit);
    void cpu_ddfd_res(Byte& reg, int bit, Word& ixiy, SignedByte& disp);
    void cpu_set_mem(Word addr, int bit);
    void cpu_res_mem(Word addr, int bit);

    Word get_ixiy_addr(Word base);

    void cpu_in(Byte& data);
    void cpu_in_imm(Byte& data);
    void cpu_out(Byte addr, Byte data);
    void cpu_out_imm(Byte data);
    void cpu_outi();
    void cpu_otir();
    void cpu_outd();
    void cpu_otdr();
    Byte cpu_cpi();
    void cpu_cpir();
    Byte cpu_cpd();
    void cpu_cpdr();
    void cpu_ini();
    void cpu_inir();
    void cpu_ind();
    void cpu_indr();
    void cpu_ldi();
    void cpu_ldir();
    void cpu_djnz();
    void cpu_ldd();
    void cpu_lddr();
    void cpu_ld_a_i();
    void cpu_ld_a_r();
    void cpu_load_reg_nnn(Word& reg);
    void cpu_exchange(Word& reg1, Word& reg2);

    void cpu_load8_ixiy(Byte& store, const Z80Register& reg);
    void cpu_load8_mem_ixiy(Byte store, const Z80Register& reg);

    void execute_cb();
    void execute_ddfd(bool is_dd);
    void execute_ddfdcb(bool is_dd);
    void execute_ed();

    void init_daa_table();
    void init_zsp_table();

    Word daa_table_[0x800]{};
    Byte zsp_table_[256]{};

    Z80Context ctx_;
};
