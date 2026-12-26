/* BIOS MBR. Loads N sectors from LBA 1 to 0x8000, then jumps.
   N is the word at offset 0x1b4, after the TPB mark. No libc.
   Prefer INT13 packet interface (AH=0x42). If missing (common on
   El Torito floppy emulation), fall back to single-sector CHS reads
   (AH=0x02) so a DVD/USB ISO can boot on bare metal.
   LBA chunks: at most 32 sectors, inside one 64KiB block. */
    .code16
    .text
    .global _start
_start:
    cli
    xorw    %ax, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    $0x7c00, %sp
    movb    %dl, drive
    sti

    movb    $0x41, %ah
    movw    $0x55aa, %bx
    int     $0x13
    jc      chs_boot
    cmpw    $0xaa55, %bx
    jne     chs_boot
    testb   $1, %cl
    jz      chs_boot

    /* ---- LBA path (HDD / USB / hard-disk El Torito) ---- */
    movw    sec_patch, %cx
    movw    $0x0800, dap_seg
    xorw    %ax, %ax
    movw    %ax, dap_off
    movw    $1, dap_lba
    movw    %ax, dap_lba+2
lba_loop:
    testw   %cx, %cx
    jz      go
    movw    dap_seg, %ax
    andw    $0x0fff, %ax
    movw    $0x1000, %bx
    subw    %ax, %bx
    shrw    $5, %bx
    cmpw    $32, %bx
    jbe     1f
    movw    $32, %bx
1:  testw   %bx, %bx
    jnz     2f
    movw    $1, %bx
2:  cmpw    %cx, %bx
    jbe     3f
    movw    %cx, %bx
3:  movw    %bx, dap_secs
    movw    %bx, %di
    movb    $0x42, %ah
    movb    drive, %dl
    movw    $dap, %si
    int     $0x13
    jc      fail
    movw    %di, %bx
    subw    %bx, %cx
    jz      go
    addw    %bx, dap_lba
    adcw    $0, dap_lba+2
    movw    %bx, %ax
    shlw    $5, %ax
    addw    %ax, dap_seg
    jmp     lba_loop

    /* ---- CHS path: one sector at a time (floppy El Torito) ---- */
chs_boot:
    movb    $18, spt
    movb    $2, heads
    movb    $0x08, %ah
    movb    drive, %dl
    int     $0x13
    jc      chs_geo
    movb    %dh, %al
    incb    %al
    movb    %al, heads
    andb    $0x3f, %cl
    testb   %cl, %cl
    jz      chs_geo
    movb    %cl, spt
chs_geo:
    movw    sec_patch, %bp       /* remaining */
    movw    $0x0800, %ax
    movw    %ax, %es
    movw    $1, %si              /* LBA low 16 (kernel fits <<65536) */
chs_loop:
    testw   %bp, %bp
    jz      go
    /* LBA(SI) -> CHS.  AX=LBA */
    movw    %si, %ax
    xorw    %dx, %dx
    movzbl  spt, %ebx
    divw    %bx                  /* AX=LBA/spt DX=sec0 */
    movb    %dl, %cl
    incb    %cl                  /* sector */
    xorw    %dx, %dx
    movzbl  heads, %ebx
    divw    %bx                  /* AX=cyl DX=head */
    movb    %dl, %dh
    movb    %al, %ch
    shrw    $2, %ax
    andb    $0xc0, %al
    andb    $0x3f, %cl
    orb     %al, %cl
    xorw    %bx, %bx
    movw    $0x0201, %ax         /* AH=02 AL=1 */
    movb    drive, %dl
    int     $0x13
    jc      fail
    decw    %bp
    incw    %si
    movw    %es, %ax
    addw    $0x20, %ax           /* +512 bytes */
    movw    %ax, %es
    jmp     chs_loop

go:
    movb    drive, %dl
    ljmp    $0x0000, $0x8000

fail:
    movw    $msg, %si
print:
    lodsb
    orb     %al, %al
    jz      hang
    movb    $0x0e, %ah
    movw    $0x0007, %bx
    int     $0x10
    jmp     print
hang:
    hlt
    jmp     hang

msg:
    .asciz  "infinit OS: disk read failed\r\n"

dap:
    .byte   16
    .byte   0
dap_secs:
    .word   0
dap_off:
    .word   0
dap_seg:
    .word   0x0800
dap_lba:
    .quad   1

drive:
    .byte   0
spt:
    .byte   18
heads:
    .byte   2

    .org    0x1b0
    .ascii  "TPB"
    .byte   0
sec_patch:
    .word   64
    .word   0
    .org    0x1be
    /* Active partition: start LBA 1. Length patched by ./make to match image. */
    .byte   0x80, 0x00, 0x02, 0x00
    .byte   0x0c, 0xfe, 0xff, 0xff
    .long   1
part_secs:
    .long   16383
    .org    0x1fe
    .word   0xaa55
