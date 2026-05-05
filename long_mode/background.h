#ifndef BACKGROUND
#define BACKGROUND

#include <globals.h>

#define BACKGROUND_SIZE ( (0x3c008a + (0x200 - 1)) & ~(0x200 - 1) )

extern uint8_t background[BACKGROUND_SIZE];

#pragma pack(push, 1)
typedef struct {
    uint16_t signature;      // "BM"
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t pixel_offset;
} bmp_file_header_t;

typedef struct {
    uint32_t header_size;
    int32_t  width;
    int32_t  height;
    uint16_t planes;
    uint16_t bpp;            // Bits Per Pixel
    uint32_t compression;
    uint32_t image_size;
    // Some other fields we don't need now...
} bmp_info_header_t;
#pragma pack(pop)

extern void load_default_background();
extern void render_background();

#endif