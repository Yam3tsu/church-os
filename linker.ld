OUTPUT_FORMAT("binary")
ENTRY("main_protected")

SECTIONS
{
    . = 0x100000;

    .text : {
        *(.text.main_protected)
        *(.text)
    }

    .rodata : {*(.rodata)}
    .data : {*(.data)}
    .bss : {*(.bss)}

    . = ALIGN(512);
}