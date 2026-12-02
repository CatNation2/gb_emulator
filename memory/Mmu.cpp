//
// Created by Sam Cassidy on 7/2/26.
//

#include "Mmu.h"

#include <cstring>
#include <exception>

Mmu::Mmu(uint8_t* cart) : ppu()
{
    memory_map.rom  = cart;
    memory_map.eram = cart + 0xA000;  // or wherever ERAM starts in the cart
    std::memset(memory_map.vram, 0, sizeof(memory_map.vram));
    std::memset(memory_map.wram, 0, sizeof(memory_map.wram));
    std::memset(memory_map.oam,  0, sizeof(memory_map.oam));
    std::memset(memory_map.io,   0, sizeof(memory_map.io));
    std::memset(memory_map.hram, 0, sizeof(memory_map.hram));
    memory_map.interrupt_enable = 0;

}

auto Mmu::read(uint16_t addr) const -> uint8_t
{
    if (addr < 0x8000) return memory_map.rom[addr];
    if (addr < 0xA000) return memory_map.vram[addr - 0x8000];
    if (addr < 0xC000) return memory_map.eram[addr - 0xA000];
    if (addr < 0xE000) return memory_map.wram[addr - 0xC000];
    if (addr < 0xFE00) return memory_map.wram[addr - 0xE000];
    if (addr < 0xFEA0) return memory_map.oam[addr - 0xFE00]; //might be wrong idk
    if (addr < 0xFF00) return 0xFF; // Unusable memory
    if (addr < 0xFF80)
    {
        if (addr < 0xFF46 && addr > 0xFF39)
            return ppu.read(addr & 0x00FF);

        return memory_map.io[addr - 0xFF00];
    }

    if (addr < 0xFFFF)
        return memory_map.hram[addr - 0xFF80];

    return memory_map.interrupt_enable;
}

auto Mmu::read16(uint16_t addr) const -> uint16_t
{
    const uint16_t lo = read(addr);
    const uint16_t hi = read(addr + 1);

    return lo | (hi << 8);
}

void Mmu::write(uint16_t addr, uint8_t value)
{
    if (addr < 0x8000)
    {
        // ROM area (MBC commands)
        // cartridge.write(addr, value);
        return;
    }
    if (addr < 0xA000)
    {
        memory_map.vram[addr - 0x8000] = value;
        return;
    }
    if (addr < 0xC000)
    {
        memory_map.eram[addr - 0xA000] = value;
        return;
    }
    if (addr < 0xE000)
    {
        memory_map.wram[addr - 0xC000] = value;
        return;
    }
    if (addr < 0xFE00)
    {
        // Echo RAM
        memory_map.wram[addr - 0xE000] = value;
        return;
    }
    if (addr < 0xFEA0)
    {
        memory_map.oam[addr - 0xFE00] = value;
        return;
    }
    if (addr < 0xFF00)
    {
        // Unusable memory
        return;
    }
    if (addr < 0xFF80)
    {
        if (addr < 0xFF46 && addr > 0xFF39) //ppu
            return ppu.write(addr & 0x00FF, value);

        memory_map.io[addr - 0xFF00] = value;
        return;
    }
    if (addr < 0xFFFF)
    {
        memory_map.hram[addr - 0xFF80] = value;
        return;
    }

    memory_map.interrupt_enable = value;
}

