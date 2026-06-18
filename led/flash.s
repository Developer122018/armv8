    mov     x0, #0x0000
    movk    x0, #0x3f20, lsl #16

    mov     x1, #4096
    str     w1, [x0]

    mov     x0, #0x001c
    movk    x0, #0x3f20, lsl #16
    mov     x1, #0x0028
    movk    x1, #0x3f20, lsl #16

    mov     w2, #16

l0:
    str     w2, [x0]
    mov     w3, #0x4240
    movk    w3, #0x000f, lsl #16
l1:
    subs    w3, w3, #1
    b.ne    l1

    str     w2, [x1]
    mov     w3, #0x4240
    movk    w3, #0x000f, lsl #16
l2:
    subs    w3, w3, #1
    b.ne    l2

    b       l0
