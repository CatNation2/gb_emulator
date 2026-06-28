//
// Created by Sam Cassidy on 6/21/26.
//

#ifndef OP_H
#define OP_H

#include <cstdint>
#include <sys/_types/_null.h>

struct instruction
{
    const char* disassembly;
    uint8_t op_len;
    void* execute;
};

inline constexpr instruction instructions[256] = {
    {"NOP", 0, nullptr},
};
#endif //OP_H
