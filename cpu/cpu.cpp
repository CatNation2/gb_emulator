//
// Created by Sam Cassidy on 6/19/26.
//

#include "cpu.h"
#include "../Macboy.h"

Cpu::Cpu(Macboy& in_mb) :
    mb(in_mb),
    mmu(in_mb.mmu)
{
    //cpu state after tetris boot rom
    registers.af = 0x1180;
    registers.bc = 0xdb00;
    registers.de = 0x0008;
    registers.hl = 0x007c;
    registers.sp = 0xfffe;
    registers.pc = 0x0100;
}

void Cpu::step()
{
    uint8_t opcode = mmu.read(registers.pc);
    auto instr = instructions[opcode];

    for (auto break_addr : breakpoints)
    {
         if (registers.pc == break_addr)
             _break();
    }

    if (instr.execute == nullptr)
    {
        std::printf("pc : 0x%X\n \t 0x%X | %s\n", registers.pc, opcode, instr.disassembly);
        throw std::runtime_error("Invalid opcode");
    }

    instr.execute(*this);

    if (just_jumped) { just_jumped = !just_jumped; return; }
    registers.pc += instr.op_len + 1;
}

void Cpu::_break()
{
    uint8_t opcode = mmu.read(registers.pc);
    auto instr = instructions[opcode];

    std::printf("BREAK : %s\n", instr.disassembly);
    std::printf("Registers:\n");
    std::printf("  AF: %04X  (%d)\n", registers.af, registers.af);
    std::printf("  BC: %04X  (%d)\n", registers.bc, registers.bc);
    std::printf("  DE: %04X  (%d)\n", registers.de, registers.de);
    std::printf("  HL: %04X  (%d)\n", registers.hl, registers.hl);
    std::printf("  SP: %04X\n", registers.sp);
    std::printf("  PC: %04X\n", registers.pc);
    std::printf("Flags:\n");
    std::printf("  Z: %d  N: %d  H: %d  C: %d\n",
        z(), n(), h(), c());

    std::cin.get();
}

void Cpu::breakpoint(const uint16_t break_addr)
{
    breakpoints.push_back(break_addr);
}

void Cpu::jump(uint16_t addr)
{
    registers.pc = addr;
    just_jumped = !just_jumped;
}

void Cpu::off_jump(const int8_t off)
{
    registers.pc += off;
};


uint8_t Cpu::z() { return (registers.f >> 7) & 1; }
uint8_t Cpu::n() { return (registers.f >> 6) & 1; }
uint8_t Cpu::h() { return (registers.f >> 5) & 1; }
uint8_t Cpu::c() { return (registers.f >> 4) & 1; }

void Cpu::z(uint8_t bit)
{
    if (bit) registers.f |= (1 << 7);
    else     registers.f &= ~(1 << 7);
}

void Cpu::n(uint8_t bit)
{
    if (bit) registers.f |= (1 << 6);
    else     registers.f &= ~(1 << 6);
}

void Cpu::h(uint8_t bit)
{
    if (bit) registers.f |= (1 << 5);
    else     registers.f &= ~(1 << 5);
}

void Cpu::c(uint8_t bit)
{
    if (bit) registers.f |= (1 << 4);
    else     registers.f &= ~(1 << 4);
}
