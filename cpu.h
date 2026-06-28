//
// Created by Sam Cassidy on 6/19/26.
//

#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <print>

typedef struct
{
    union { struct { uint8_t f, a; }; uint16_t af; };
    union { struct { uint8_t c, b; }; uint16_t bc; };
    union { struct { uint8_t e, d; }; uint16_t de; };
    union { struct { uint8_t l, h; }; uint16_t hl; };
} registers_t;

class Cpu
{
public:
    registers_t registers;

    Cpu()
    {
        registers.af = 0x1234;
        std::printf("0x%x", registers.f);
    }

};



#endif //CPU_H
