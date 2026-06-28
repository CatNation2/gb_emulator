#include <iostream>
#include <string>

#include "cpu.h"
#include "rom/rom.h"

int main()
{
    std::string path = "/Users/samcassidy/Documents/gb_roms/tetris.gb";

    Rom rom(path);

    std::printf("%d", rom.rom_kb_size());
    return 0;
}