//
// Created by Sam Cassidy on 9/14/26.
//

#ifndef PPU_H
#define PPU_H
#include <cstdint>

#define LCD_ENABLE      7
#define WIN_MAP_AREA    6
#define WINDOW_ENABLE   5
#define BG_WIN_TILES    4
#define BG_MAP_AREA     3
#define OBJ_SIZE        2
#define OBJ_ENABLE      1
#define BG_WIN_ENABLE   0


class Ppu
{
public:
    Ppu() = default;
    ~Ppu() = default;

    [[nodiscard]] uint8_t read(uint8_t addr) const;
    void write(uint8_t addr, uint8_t data);

    struct
    {
        uint8_t lcdc;
        uint8_t stat;
        uint8_t scy;
        uint8_t scx;
        uint8_t ly;
        uint8_t lyc;
    } regs;
};



#endif //PPU_H
