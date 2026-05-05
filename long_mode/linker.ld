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
    .data : {
        *(.data)
        . = ALIGN(512);
    }
    _kernel_end = .;

    .stack (NOLOAD) : {*(.stack)}

    _bss_start = .;
    .bss (NOLOAD) : {*(.bss)}

    .boot_bss (NOLOAD) : {
        *(.boot_bss.*)
    }
    _bss_end = .;
}