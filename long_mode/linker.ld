OUTPUT_FORMAT("binary")
ENTRY("main")

SECTIONS
{
    . = 0x200000;

    .text : {
        *(.text.init)
        *(.text)
    }

    .rodata : {*(.rodata)}
    .data : {*(.data)}
    .bss : {*(.bss)}

    . = ALIGN(512);
}