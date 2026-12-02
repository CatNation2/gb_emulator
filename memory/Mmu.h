//
// Created by Sam Cassidy on 7/2/26.
//

#ifndef MMU_H
#define MMU_H
#include <cstdint>
#include "Ppu.h"

typedef struct
{
    uint8_t* rom;                 // points to cartridge data
    uint8_t* eram;                // points to cartridge RAM

    uint8_t vram[0x2000];
    uint8_t wram[0x2000];
    uint8_t oam[0xA0];
    uint8_t io[0x80];
    uint8_t hram[0x7F];
    uint8_t interrupt_enable;
} memory_map_t;

class Mmu
{
public:
    Mmu() = default;
    explicit Mmu(uint8_t* cart);

    auto read(uint16_t addr) const -> uint8_t;
    auto read16(uint16_t addr) const -> uint16_t;

    void write(uint16_t addr, uint8_t value);

private:
    memory_map_t memory_map;
    Ppu ppu;
};

#endif //MMU_H
