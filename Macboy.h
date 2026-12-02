//
// Created by Sam Cassidy on 7/1/26.
//

#ifndef MACBOY_H
#define MACBOY_H

#include <string>

#include "cpu/cpu.h"
#include "rom/rom.h"
#include "memory/Mmu.h"

class Macboy
{
public:
    Cpu cpu;
    Rom rom;
    Mmu mmu;

    explicit Macboy(std::string rom_path);
};



#endif //MACBOY_H
