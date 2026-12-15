ENTRY(_start)
MEMORY {
    L2 (rwx) : ORIGIN = 0x1C000000, LENGTH = 0x80000
}
SECTIONS {
    .text : { *(.text*) } > L2
    .rodata : { *(.rodata*) } > L2
    .data : { *(.data*) } > L2
    .bss : { *(.bss*) } > L2
}
