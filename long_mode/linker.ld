OUTPUT_FORMAT("binary")
ENTRY("main")

SECTIONS
{
    . = 0xffffffff80200000;

    _boot_start = .;
    .boot_text : {
        *(.boot_text.init)
        *(.boot_text.*)
    }

    .boot_data : {
        *(.boot_data.*)
        . = ALIGN(512);
    }
    _boot_end = .;


    _kernel_start = .;
    .text : {
        *(.text)
    }

    .rodata : {*(.rodata)}
    .data : {*(.data)}
    _kernel_end = .;
    .bss : {*(.bss)}
    
    .boot_bss : {
        *(.boot_bss.*)
    }
    . = ALIGN(512);
}