MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00000, LENGTH = 32K
  RAM (rw)    : ORIGIN = 0x01000100, LENGTH = 2K
}
SECTIONS { .text : { *(.text*) } > FLASH .data : { *(.data*) } > RAM .bss : { *(.bss*) } > RAM }