//
// Created by Sam Cassidy on 6/25/26.
//

#ifndef ROM_H
#define ROM_H

#include <string>
#include <cstdint>

typedef struct __attribute__((packed))
{
    uint8_t entry_point[4];        // 0x0100-0x0103
    uint8_t nintendo_logo[48];     // 0x0104-0x0133
    char title[16];                // 0x0134-0x0143
    uint8_t cgb_flag;              // 0x0143
    uint16_t new_licensee_code;    // 0x0144-0x0145
    uint8_t sgb_flag;              // 0x0146
    uint8_t cartridge_type;        // 0x0147
    uint8_t rom_size;              // 0x0148
    uint8_t ram_size;              // 0x0149
    uint8_t destination_code;      // 0x014A
    uint8_t old_licensee_code;     // 0x014B
    uint8_t mask_rom_version;      // 0x014C
    uint8_t header_checksum;       // 0x014D
    uint16_t global_checksum;      // 0x014E-0x014F
} cartridge_header_t;

typedef struct
{
    uint8_t buf[0x100];
    cartridge_header_t header;
} cartridge_t;

class Rom {
public:
    Rom() = default;
    Rom(const Rom&) = default;
    Rom(Rom&&) = default;

    Rom& operator = (const Rom&) = default;
    Rom& operator = (Rom&&) = default;

    explicit Rom(const std::string& path);
    ~Rom() = default;

    const char* get_title();
    const uint8_t rom_kb_size();
    const uint8_t get_ram_size();
    const uint8_t* get_entry();
    uint8_t* get_cart();

private:
    cartridge_t* cart;

};

#endif //ROM_H
