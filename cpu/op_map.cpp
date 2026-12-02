//
// Created by Sam Cassidy on 6/21/26.
//
#include <optional>

#include "op_map.h"
#include "cpu.h"

uint8_t& decode_src(Cpu &cpu, uint8_t op)
{
    static uint8_t hl_dref;
    auto& registers = cpu.registers;
    uint8_t bits = op & 0x7;

    switch (bits)
    {
        case 0: return registers.b;
        case 1: return registers.c;
        case 2: return registers.d;
        case 3: return registers.e;
        case 4: return registers.h;
        case 5: return registers.l;
        case 6:
            hl_dref = cpu.mmu.read(cpu.registers.hl);
            return hl_dref;
        case 7: return registers.a;
        default: throw std::runtime_error("decode_src: invalid register");
    }

}

uint16_t& decode_reg16(Cpu& cpu, uint8_t op)
{
    auto& registers = cpu.registers;

    switch ((op & 0x30) >> 4)
    {
        case 0: return registers.bc;
        case 1: return registers.de;
        case 2: return registers.hl;
        case 3: return registers.sp;
        default: throw std::runtime_error("decode_reg16: invalid register");
    }

}

void nop(Cpu& cpu) {};

//jumps
void jp_n16(Cpu& cpu)
{
    const uint16_t addr = cpu.mmu.read16(cpu.registers.pc + 1);
    cpu.jump(addr);
}

void jr_nz(Cpu& cpu)
{
    const auto off = static_cast<int8_t>(cpu.mmu.read(cpu.registers.pc + 1));
    if (!cpu.z())
        cpu.off_jump(off);
}

//8 bit arithmetic
void add(Cpu& cpu)
{
    auto& registers = cpu.registers;
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t x = decode_src(cpu, op);
    uint16_t r = registers.a + x;

    cpu.z(((r & 0xFF) == 0));
    cpu.n(0);
    cpu.h((registers.a & 0xF) + (x & 0xF) > 0xF);
    cpu.c(r > 0xFF);
    registers.a = r & 0xFF;
}

void adc(Cpu& cpu)
{
    cpu._break();
}

void sub(Cpu& cpu)
{
    cpu._break();
}


void xor_(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t r = decode_src(cpu, op);

    cpu.registers.a ^= r;

    cpu.z(cpu.registers.a == 0);
    cpu.n(0);
    cpu.h(0);
    cpu.c(0);

}

void inc(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t src = decode_src(cpu, op);
    cpu._break();

}

void dec(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    uint8_t& dst = decode_dst(cpu, op);

    cpu.z(dst == 1);
    cpu.h(dst == 0);
    cpu.n(1);
    dst--;
}

//8 bit ld instructions
void ld_r8_r8(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t src = decode_src(cpu, op);
    uint8_t& dst = decode_dst(cpu, op);

    dst = src;
}

void ld_hl_ref_r8(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t src = decode_src(cpu, op);

    cpu.mmu.write(cpu.registers.hl, src);
}

void ld_r8_n8(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t n8 = cpu.mmu.read(cpu.registers.pc + 1);
    uint8_t& dst = decode_dst(cpu, op);

    if (((op >> 3) & 0x7) == 6) //[HL]
    {
        cpu.mmu.write(cpu.registers.hl, n8);
        return;
    }

    dst = n8;
}

void ld_r16_ref_a(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    const uint8_t src = cpu.registers.a;

    switch ((op & 0x30) >> 4)
    {
        case 0x0: cpu.mmu.write(cpu.registers.bc, src); break;
        case 0x1: cpu.mmu.write(cpu.registers.de, src); break;
        case 0x2:
            cpu.mmu.write(cpu.registers.hl, src);
            cpu.registers.hl++;
            break;
        case 0x3:
            cpu.mmu.write(cpu.registers.hl, src);
            cpu.registers.hl--;
            break;
        default: throw std::runtime_error("ld_r16_ref_a: invalid register");
    }

}

void ld_a_r16_ref(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);
    uint8_t& reg_a = cpu.registers.a;

    switch ((op & 0x30) >> 4)
    {
        case 0x0: reg_a = cpu.mmu.read(cpu.registers.bc); break;
        case 0x1: reg_a = cpu.mmu.read(cpu.registers.de); break;
        case 0x2:
            reg_a = cpu.mmu.read(cpu.registers.hl);
            cpu.registers.hl++;
            break;
        case 0x3:
            reg_a = cpu.mmu.read(cpu.registers.hl);
            cpu.registers.hl--;
            break;
        default: throw std::runtime_error("ld_a_r16_ref: invalid register");

    }
}

void ld_a16_ref_a(Cpu& cpu)
{
    const uint8_t src = cpu.registers.a;
    const uint16_t addr = cpu.mmu.read16(cpu.registers.pc + 1); 

    cpu.mmu.write(addr, src);
}

void ld_a_a16_ref(Cpu& cpu)
{
    const uint16_t addr = cpu.mmu.read16(cpu.registers.pc + 1);
    cpu.registers.a = cpu.mmu.read(addr);
}

//16 bit ld instructions
void ld_r16_n16(Cpu& cpu)
{
    const uint8_t op = cpu.mmu.read(cpu.registers.pc);

    const uint16_t src = cpu.mmu.read16(cpu.registers.pc + 1); 
    uint16_t& dst = decode_reg16(cpu, op);

    dst = src;
    //cpu._break();
}

void ld_n16_ref_sp(Cpu& cpu)
{
    const uint16_t src = cpu.registers.sp;
    const uint16_t addr = cpu.mmu.read16(cpu.registers.pc + 1); 

    cpu.mmu.write(addr, src);
}

void ld_hl_sp_e8(Cpu& cpu)
{
    cpu._break();
}

void ld_sp_hl(Cpu& cpu)
{
    cpu.registers.sp = cpu.registers.hl;
}

void ld_r16_e8(Cpu& cpu)
{
    const uint16_t addr = cpu.mmu.read16(cpu.registers.pc + 1); 

    cpu.registers.sp = addr;
}

//high ld 0xFF00 + addr
void ldh_n8_ref_a(Cpu& cpu)
{
    const uint8_t a = cpu.registers.a;
    const uint8_t idx = cpu.mmu.read(cpu.registers.pc + 1);
    if ((idx | 0xFF00) > 0xFF39)
    {
        std::printf("%x\n", (idx | 0xFF00));
        cpu._break();
    }

    cpu.mmu.write(0xFF00 + idx, a);
}

void ldh_a_n8_ref(Cpu& cpu)
{
    const uint8_t idx = cpu.mmu.read(cpu.registers.pc + 1);
    const uint8_t value = cpu.mmu.read(idx | 0xFF00 );
    if ((idx | 0xFF00) > 0xFF00)
    {
        std::printf("%x\n", (idx | 0xFF00));
        cpu._break();
    }
    cpu.registers.a = value;
}

//cp instr
void cp_a_n8(Cpu &cpu)
{
    cpu._break();
    const uint8_t n8 = cpu.mmu.read(cpu.registers.pc + 1);
    const uint16_t r = cpu.registers.a - n8;

    cpu.z(r == 0);
    cpu.c(r < 0);
    cpu.h((r & 0xF0) > 0);
    cpu.n(1);
}


void di(Cpu& cpu)
{
    //yeah need to implement ts eventually
}
