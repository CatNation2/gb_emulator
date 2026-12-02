//
// Created by Sam Cassidy on 7/1/26.
//8

//tileset starts at 0x2817, and ends at 0x282a

#include "Macboy.h"
#include "cpu/op_map.h"

Macboy::Macboy(std::string rom_path) :
    rom(rom_path),
    mmu(rom.get_cart()),
    cpu(*this)
{
    cpu.breakpoint(0x2817);
    cpu.breakpoint(0x02b8);
    try
    {
        while (true)
            cpu.step();
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception hit: " << e.what() << std::endl;
        cpu._break();
    }
}
