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

    .padding : {
        FILL(0);
        . = NEXT(512) - 1;
        BYTE(0);
    }

    .bss : {*(.bss)}

    . = ALIGN(512);
}