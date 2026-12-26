/* 16-bit trampoline at 0x8000, then long mode.
   Identity-maps PAGE_MAP_BYTES using 2 MiB pages.
   Page tables sit at PAGE_TABLE_BASE (above stack) so size changes
   cannot crush the kernel or stack. No libc. */
#include "paging.h"

    .section .boot, "ax"
    .code16
    .global _boot16
_boot16:
    cli
    xorw    %ax, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    $0x7c00, %sp

    inb     $0x92, %al
    orb     $2, %al
    outb    %al, $0x92

    lgdt    gdt_desc
    movl    %cr0, %eax
    orl     $1, %eax
    movl    %eax, %cr0
    ljmp    $0x08, $pm32

    .code32
pm32:
    movw    $0x10, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movl    $0x7c00, %esp

    /*
     * Clear page-table arena (PAGE_TABLE_BASE .. + enough for this map).
     * Present: PML4 + PDPT + N PD pages (N = ceil(map/1GiB)).
     */
    movl    $PAGE_TABLE_BASE, %edi
    movl    $(PAGE_TABLE_ARENA / 4), %ecx
    xorl    %eax, %eax
    rep     stosl

    /* PML4[0] → PDPT at BASE+0x1000 */
    movl    $(PAGE_TABLE_BASE + 0x1000 + 0x003), %eax
    movl    %eax, PAGE_TABLE_BASE

    /* How many 2 MiB pages / PD tables? */
    /* npages = PAGE_MAP_BYTES / 2MiB ; npd = (npages+511)/512 */
    movl    $(PAGE_MAP_BYTES / PAGE_2M), %ebx /* ebx = npages (low 32; map ≤ 4G at asm if needed) */
#if (PAGE_MAP_BYTES / PAGE_2M) > 0xffffffff
#error "PAGE_MAP_BYTES too large for 32-bit boot stub; use ≤ 512 GiB or extend entry.S"
#endif
    movl    %ebx, %eax
    addl    $511, %eax
    shrl    $9, %eax /* eax = npd */
    movl    %eax, %esi /* esi = npd */

    /* Cap npd by arena: reserve 2 pages for PML4+PDPT */
    movl    $(PAGE_TABLE_ARENA / 4096 - 2), %ecx
    cmpl    %ecx, %esi
    jbe     1f
    movl    %ecx, %esi
1:
    /* PDPT[i] → PD at BASE+0x2000 + i*0x1000, for i in 0..npd-1 */
    movl    $0, %edi
2:
    cmpl    %esi, %edi
    jae     3f
    movl    %edi, %eax
    shll    $12, %eax /* i * 4096 */
    addl    $(PAGE_TABLE_BASE + 0x2000 + 0x003), %eax
    movl    %edi, %ecx
    shll    $3, %ecx /* i * 8 */
    movl    $(PAGE_TABLE_BASE + 0x1000), %ebx
    addl    %ecx, %ebx
    movl    %eax, (%ebx)
    incl    %edi
    jmp     2b
3:
    /* Fill PD entries: 2 MiB pages with present+write+PS (0x83) */
    movl    $(PAGE_TABLE_BASE + 0x2000), %edi
    movl    $0x83, %eax
    xorl    %edx, %edx
    movl    %esi, %ecx
    shll    $9, %ecx /* npd * 512 entries */
4:
    testl   %ecx, %ecx
    jz      5f
    movl    %eax, (%edi)
    movl    %edx, 4(%edi)
    addl    $0x200000, %eax
    adcl    $0, %edx
    addl    $8, %edi
    decl    %ecx
    jmp     4b
5:
    movl    $PAGE_TABLE_BASE, %eax
    movl    %eax, %cr3
    movl    %cr4, %eax
    orl     $0x20, %eax
    movl    %eax, %cr4
    movl    $0xc0000080, %ecx
    rdmsr
    orl     $0x100, %eax
    wrmsr
    movl    %cr0, %eax
    orl     $0x80000000, %eax
    movl    %eax, %cr0
    ljmp    $0x18, $lm64

    .code64
lm64:
    movw    $0x20, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    %ax, %fs
    movw    %ax, %gs
    /* Stack above kernel .bss; page tables are above this at PAGE_TABLE_BASE. */
    movq    $0x200000, %rsp
    xorl    %ebp, %ebp
    /*
     * Zero .bss (_bss_start .. _end). objcopy -O binary omits NOBITS, so without
     * this, statics (usb_ok, mail state, …) can be leftover RAM garbage. That
     * hung QEMU after splash when getc_nb → mouse_poll ran before mouse_init.
     * BSS lives at 0x120000, above the VGA/BIOS hole. Do not clear from
     * _payload — that range runs through A0000 and faults on ROM.
     * Same clear is required on bare metal.
     */
    movq    $_bss_start, %rdi
    movq    $_end, %rcx
    subq    %rdi, %rcx
    jbe     2f
    xorl    %eax, %eax
    rep     stosb
2:
    movzbq  %dl, %rdi
    call    kmain
1:
    hlt
    jmp     1b

    .align  8
gdt:
    .quad   0
    .quad   0x00cf9a000000ffff
    .quad   0x00cf92000000ffff
    .quad   0x00af9a000000ffff
    .quad   0x00af92000000ffff
gdt_end:
gdt_desc:
    .word   gdt_end - gdt - 1
    .long   gdt
