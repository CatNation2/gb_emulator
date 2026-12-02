//
// Created by Sam Cassidy on 6/25/26.
//
#include <cstdint>
#include <fstream>
#include <print>
#include <exception>

#include "rom.h"

//Users/samcassidy/Documents/gb_roms/tetris.gb

Rom::Rom(const std::string& path)
{
    std::ifstream rom_file;

    rom_file.open(path, std::ios::binary | std::ios::ate);
    if (!rom_file.is_open())
        return;

    std::streampos file_size = rom_file.tellg();
    rom_file.seekg(0, std::ios::beg);

    cart = static_cast<cartridge_t*>(malloc(file_size));
    rom_file.read(reinterpret_cast<char*>(cart), file_size);
}

const char* Rom::get_title()
{
    return cart->header.title;
}

const uint8_t Rom::get_ram_size()
{
    return cart->header.ram_size;
}

const uint8_t Rom::rom_kb_size()
{
    return 32 * (1 << cart->header.rom_size);
}

const uint8_t* Rom::get_entry()
{
    return cart->header.entry_point;
}

uint8_t* Rom::get_cart()
{
    return reinterpret_cast<uint8_t*>(cart);
}




