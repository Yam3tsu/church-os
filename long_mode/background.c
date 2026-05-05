#include "background.h"

#include "pata.h"
#include "graphics.h"
#include <io.h>
#include <string.h>

uint8_t background[BACKGROUND_SIZE] = {0};

void load_default_background(){
    uint32_t background_sectors = (BACKGROUND_SIZE / 512) + ((BACKGROUND_SIZE % 512) ? 1 : 0);
    pata_read(kernel_last_sector, background_sectors, background, BACKGROUND_SIZE);
}

void render_background(){
    bmp_file_header_t* headers = (bmp_file_header_t*)background;
    bmp_info_header_t* info_headers = (bmp_info_header_t*)(background + sizeof(bmp_file_header_t));
    uint32_t* pixels = (uint32_t*)(background + headers->pixel_offset);

    int32_t width = info_headers->width;
    int32_t height = info_headers->height;

    printf("Segnatura: 0x%x\n", headers->signature);
    printf("bpp: %d\nDimension: %dx%d\n", info_headers->bpp, width, height);

    for (int y = 0;y < height;y++){
        for (int x = 0;x < width;x++){
            int bmp_y = (height - 1) - y;
            put_pixel(pixels[x + bmp_y * width], x, y);
        }
    }
}