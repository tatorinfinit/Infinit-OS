ENTRY(_boot16)
SECTIONS
{
    . = 0x8000;
    .boot : {
        *(.boot)
    }
    .text : {
        *(.text .text.*)
    }
    .rodata : {
        *(.rodata .rodata.*)
    }
    .data : {
        *(.data .data.*)
    }
    _payload = .;
    /* BSS must sit above the 640K–1M hole. A0000–FFFFF is VGA and BIOS,
     * so a static placed there reads back as 0xFF and the boot faults.
     * Stack is 0x200000 growing down. Page tables start at 0x1000000. */
    . = 0x120000;
    _bss_start = .;
    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    }
    _end = .;
    ASSERT(_bss_start == 0x120000, "bss left the high-RAM slot")
    ASSERT(_end < 0x1F0000, "bss overlaps the kernel stack")
    /* entry.S clears [_bss_start, _end) before kmain.
     * _payload stays the end of the loaded image (IFS kernel size). */

    /DISCARD/ : { *(.eh_frame) *(.eh_frame.*) *(.comment) *(.note*) }
}
