#ifndef GRAPHICS
#define GRAPHICS

#include <paging.h>

#define GRAPHIC_BUFFER_ADDRESS 0xffffffff00000000ULL

#define VGA_MODE_INFORMATION PHYS_TO_VIRT(0x8000)
#define VGA_MODE_INFORMATION_BUFFER_OFFSET 0x28

typedef struct __attribute__((packed)) vga_mode_information{
    uint16_t mode_attribute;
    uint8_t window_a_attribute;
    uint8_t window_b_attribute;
    uint16_t window_granularity;
    uint16_t window_size;
    uint16_t start_segment_a;
    uint16_t start_segment_b;
    uint32_t far_windows_position;
    uint16_t bytes_per_scan;

    uint16_t width;
    uint16_t heigth;
    uint8_t width_of_character;
    uint8_t heigth_of_character;
    uint8_t planes_number;
    uint8_t bits_per_pixel;
    uint8_t banks_number;
    uint8_t memory_model_type;
    uint8_t bank_size;
    uint8_t image_pages_number;
    uint8_t reserved;

    uint8_t red_mask_size;
    uint8_t red_field_position;
    uint8_t green_mask_size;
    uint8_t green_field_position;
    uint8_t blue_mask_size;
    uint8_t blue_field_position;
    uint8_t reserved_mask_size;
    uint8_t reserved_field_position;
    uint8_t direct_color_mode_info;

    uint32_t video_buffer;

}vga_mode_information_t;

extern vga_mode_information_t* vga_mode_information;
extern uint16_t graphic_pitch;
extern uint32_t* graphic_buffer;
extern uint16_t graphic_width;
extern uint16_t graphic_heigth;


extern void init_graphic();
extern void put_pixel(uint32_t rgb, uint32_t x, uint32_t y);
extern void put_block(uint32_t rgb, uint32_t x, uint32_t y, uint32_t width, uint32_t heigth);

#endif