/* infinit OS bones. 64-bit long mode only.
   Port I/O, block move, VGA fill, and the divide the filesystem
   uses to print sizes. No libc. */
    .section .text
    .code64

    .global port_outb
    .global port_inb
    .global port_outw
    .global port_inw
    .global port_outl
    .global port_inl
    .global mem_copy
    .global mem_set
    .global mem_move
    .global u64_div
    .global u64_div10
    .global vga_copy
    .global vga_fill

/* void port_outb(u16 port, u8 val) */
port_outb:
    mov     %rdi, %rdx
    mov     %rsi, %rax
    out     %al, %dx
    ret

/* u8 port_inb(u16 port) */
port_inb:
    mov     %rdi, %rdx
    xor     %rax, %rax
    in      %dx, %al
    ret

/* void port_outw(u16 port, u16 val) */
port_outw:
    mov     %rdi, %rdx
    mov     %rsi, %rax
    out     %ax, %dx
    ret

/* u16 port_inw(u16 port) */
port_inw:
    mov     %rdi, %rdx
    xor     %rax, %rax
    in      %dx, %ax
    ret

/* void port_outl(u16 port, u32 val) */
port_outl:
    mov     %rdi, %rdx
    mov     %rsi, %rax
    out     %eax, %dx
    ret

/* u32 port_inl(u16 port) */
port_inl:
    mov     %rdi, %rdx
    xor     %rax, %rax
    in      %dx, %eax
    ret

/* void mem_copy(void *dst, const void *src, u64 n) — prefer 8-byte moves */
mem_copy:
    mov     %rdx, %rcx
    cmp     $8, %rcx
    jb      2f
    mov     %rcx, %rax
    shr     $3, %rcx
    and     $7, %rax
    rep     movsq
    mov     %rax, %rcx
2:
    rep     movsb
    ret

/* void mem_set(void *dst, u64 val, u64 n) — byte fill */
mem_set:
    mov     %rsi, %rax
    mov     %rdx, %rcx
    rep     stosb
    ret

/* void mem_fill32(void *dst, u32 val, u64 count) — 32-bit word fill */
    .global mem_fill32
mem_fill32:
    mov     %esi, %eax
    mov     %rdx, %rcx
    rep     stosl
    ret

/* void mem_move(void *dst, const void *src, u64 n)  overlap safe */
mem_move:
    cmp     %rsi, %rdi
    jbe     1f
    lea     -1(%rdi,%rdx), %rdi
    lea     -1(%rsi,%rdx), %rsi
    mov     %rdx, %rcx
    std
    rep     movsb
    cld
    ret
1:
    mov     %rdx, %rcx
    rep     movsb
    ret

/* void u64_div(u64 n, u64 d, u64 *q, u64 *r) */
u64_div:
    mov     %rdx, %r8
    mov     %rcx, %r9
    mov     %rdi, %rax
    xor     %rdx, %rdx
    div     %rsi
    mov     %rax, (%r8)
    mov     %rdx, (%r9)
    ret

/* void u64_div10(u64 v, u64 *q, u64 *r) */
u64_div10:
    mov     %rdx, %r8
    mov     %rdi, %rax
    xor     %rdx, %rdx
    mov     $10, %rcx
    div     %rcx
    mov     %rax, (%rsi)
    mov     %rdx, (%r8)
    ret

/* void vga_copy(void *dst, const void *src, u64 words) */
vga_copy:
    mov     %rdx, %rcx
    rep     movsw
    ret

/* void vga_fill(void *dst, u16 word, u64 words) */
vga_fill:
    mov     %rsi, %rax
    mov     %rdx, %rcx
    rep     stosw
    ret

/*
 * Kernel-resident HomeDesk blit (machine code).
 * void fb_roundbox(int x, int y, int w, int h, int rad, u32 color)
 * SysV: rdi=x rsi=y rdx=w rcx=h r8=rad r9=color
 * Fills the runtime shadow (sh_buf / sh_w / sh_h from house.c).
 */
    .global fb_roundbox
    .global fb_fill_span
    .extern sh_w
    .extern sh_h
    .extern sh_buf
/* void fb_fill_span(int x, int y, int n, u32 color) — one horizontal run.
 * Clips to current sh_w × sh_h so roundbox near edges never overruns. */
fb_fill_span:
    test    %edx, %edx
    jle     .fs_done
    cmp     $0, %esi
    jl      .fs_done
    movl    sh_h(%rip), %eax
    cmp     %eax, %esi
    jge     .fs_done
    /* clip left: if x < 0, n += x, x = 0 */
    cmp     $0, %edi
    jge     .fs_xok
    add     %edi, %edx
    jle     .fs_done
    xor     %edi, %edi
.fs_xok:
    movl    sh_w(%rip), %r9d
    cmp     %r9d, %edi
    jge     .fs_done
    mov     %edx, %eax
    add     %edi, %eax
    cmp     %r9d, %eax
    jle     .fs_ok
    mov     %r9d, %edx
    sub     %edi, %edx
    jle     .fs_done
.fs_ok:
    /* dst = sh_buf + ((y*sh_w)+x)*4 */
    mov     %esi, %eax
    imull   sh_w(%rip), %eax
    add     %edi, %eax
    shl     $2, %eax
    movq    sh_buf(%rip), %rdi
    add     %rax, %rdi
    mov     %ecx, %eax
    mov     %edx, %ecx
    rep     stosl
.fs_done:
    ret

fb_roundbox:
    push    %rbp
    mov     %rsp, %rbp
    sub     $16, %rsp
    push    %rbx
    push    %r12
    push    %r13
    push    %r14
    push    %r15
    /* r12=x r13=y r14=w r15=h rbx=rad ; color at -4(%rbp) */
    mov     %rdi, %r12
    mov     %rsi, %r13
    mov     %rdx, %r14
    mov     %rcx, %r15
    mov     %r8, %rbx
    mov     %r9d, -4(%rbp)
    test    %r14d, %r14d
    jle     .rb_done
    test    %r15d, %r15d
    jle     .rb_done
    test    %ebx, %ebx
    jns     .rb_radok
    xor     %ebx, %ebx
.rb_radok:
    mov     %ebx, %eax
    add     %eax, %eax
    cmp     %r14d, %eax
    jle     .rb_radw
    mov     %r14d, %eax
    shr     $1, %eax
    mov     %eax, %ebx
.rb_radw:
    mov     %ebx, %eax
    add     %eax, %eax
    cmp     %r15d, %eax
    jle     .rb_radh
    mov     %r15d, %eax
    shr     $1, %eax
    mov     %eax, %ebx
.rb_radh:
    test    %ebx, %ebx
    jg      .rb_round
    /* flat fill: every row full width */
    xor     %r8d, %r8d
.rb_flat_y:
    cmp     %r15d, %r8d
    jge     .rb_done
    mov     %r12d, %edi
    mov     %r13d, %esi
    add     %r8d, %esi
    mov     %r14d, %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    inc     %r8d
    jmp     .rb_flat_y

.rb_round:
    /* center slab: x+r, y, w-2r, h */
    mov     %r14d, %edx
    mov     %ebx, %eax
    add     %eax, %eax
    sub     %eax, %edx
    jle     .rb_sides
    mov     %edx, -8(%rbp)       /* center width */
    xor     %r8d, %r8d
.rb_cen_y:
    cmp     %r15d, %r8d
    jge     .rb_sides
    mov     %r12d, %edi
    add     %ebx, %edi
    mov     %r13d, %esi
    add     %r8d, %esi
    mov     -8(%rbp), %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    inc     %r8d
    jmp     .rb_cen_y

.rb_sides:
    /* left + right middle bands: height h-2r starting y+r */
    mov     %r15d, %eax
    mov     %ebx, %edx
    add     %edx, %edx
    sub     %edx, %eax
    jle     .rb_corners
    mov     %eax, -8(%rbp)       /* mid_h */
    xor     %r8d, %r8d
.rb_side_y:
    cmp     -8(%rbp), %r8d
    jge     .rb_corners
    /* left */
    mov     %r12d, %edi
    mov     %r13d, %esi
    add     %ebx, %esi
    add     %r8d, %esi
    mov     %ebx, %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    /* right */
    mov     %r12d, %edi
    add     %r14d, %edi
    sub     %ebx, %edi
    mov     %r13d, %esi
    add     %ebx, %esi
    add     %r8d, %esi
    mov     %ebx, %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    inc     %r8d
    jmp     .rb_side_y

.rb_corners:
    /* quarter-circle corners via horizontal spans */
    xor     %r8d, %r8d            /* yy */
.rb_cy:
    cmp     %ebx, %r8d
    jge     .rb_done
    /* maxx = count of xx in [0,r) with xx^2+yy^2 <= r^2 */
    xor     %ecx, %ecx            /* maxx */
    xor     %r11d, %r11d          /* xx */
.rb_cx:
    cmp     %ebx, %r11d
    jge     .rb_gotx
    mov     %r11d, %eax
    imul    %eax, %eax
    mov     %r8d, %edx
    imul    %edx, %edx
    add     %edx, %eax
    mov     %ebx, %edx
    imul    %edx, %edx
    cmp     %edx, %eax
    jg      .rb_gotx
    mov     %r11d, %eax
    inc     %eax
    mov     %eax, %ecx
    inc     %r11d
    jmp     .rb_cx
.rb_gotx:
    test    %ecx, %ecx
    jle     .rb_cynext
    mov     %ecx, -8(%rbp)       /* maxx */
    /* TL: y = y+r-1-yy, x = x+r-maxx, n = maxx */
    mov     %r12d, %edi
    add     %ebx, %edi
    sub     %ecx, %edi
    mov     %r13d, %esi
    add     %ebx, %esi
    dec     %esi
    sub     %r8d, %esi
    mov     %ecx, %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    /* TR */
    mov     %r12d, %edi
    add     %r14d, %edi
    sub     %ebx, %edi
    mov     %r13d, %esi
    add     %ebx, %esi
    dec     %esi
    sub     %r8d, %esi
    mov     -8(%rbp), %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    /* BL */
    mov     %r12d, %edi
    add     %ebx, %edi
    sub     -8(%rbp), %edi
    mov     %r13d, %esi
    add     %r15d, %esi
    sub     %ebx, %esi
    add     %r8d, %esi
    mov     -8(%rbp), %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
    /* BR */
    mov     %r12d, %edi
    add     %r14d, %edi
    sub     %ebx, %edi
    mov     %r13d, %esi
    add     %r15d, %esi
    sub     %ebx, %esi
    add     %r8d, %esi
    mov     -8(%rbp), %edx
    mov     -4(%rbp), %ecx
    call    fb_fill_span
.rb_cynext:
    inc     %r8d
    jmp     .rb_cy

.rb_done:
    pop     %r15
    pop     %r14
    pop     %r13
    pop     %r12
    pop     %rbx
    mov     %rbp, %rsp
    pop     %rbp
    ret
