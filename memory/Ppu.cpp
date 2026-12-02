//
// Created by Sam Cassidy on 9/14/26.
//

#include "Ppu.h"

uint8_t Ppu::read(const uint8_t addr) const
{
    switch (addr & 0xF)
    {
        case 0x0: return regs.lcdc;
        case 0x1: return regs.stat;
        case 0x2: return regs.scy;
        case 0x3: return regs.scx;
        case 0x4: return regs.ly;
        case 0x5: return regs.lyc;
        default: return 0x0;
    }
}

void Ppu::write(const uint8_t addr, const uint8_t data)
{
    switch (addr & 0xF)
    {
        case 0x0: regs.lcdc = data;
        case 0x1: regs.stat = (data & 0xf8) | (regs.stat & 0x7);
        case 0x2: regs.scy = data;
        case 0x3: regs.scx = data;
        case 0x4: return;
        case 0x5: regs.lyc = data;
        default: return;
    }
}

