//
// Created by Sam Cassidy on 6/19/26.
//

#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <vector>

#include "op_map.h"
#include "../memory/Mmu.h"

class Macboy;

typedef struct
{
    union { struct { uint8_t f, a; }; uint16_t af; };
    union { struct { uint8_t c, b; }; uint16_t bc; };
    union { struct { uint8_t e, d; }; uint16_t de; };
    union { struct { uint8_t l, h; }; uint16_t hl; };
    uint16_t sp, pc;
} registers_t;

class Cpu
{
public:
    Mmu& mmu;

    explicit Cpu(Macboy& in_mb);

    void step();
    void _break();
    void breakpoint(uint16_t break_addr);
    void jump(uint16_t addr);
    void off_jump(int8_t off);

    uint8_t z(), n(), h(), c();
    void z(uint8_t bit), n(uint8_t bit), h(uint8_t bit), c(uint8_t bit);

    registers_t registers{};

private:
    Macboy& mb;
    std::vector<uint16_t> breakpoints;
    bool just_jumped = false;

};

#endif //CPU_H
