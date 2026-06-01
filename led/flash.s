.section .text.boot           // Put this code at the start.
.global _start                // Make start function available to the linker.
_start:
    mov  x0, #0x0000          // Put the address of the word containing our FSEL2 into x0.
    movk x0, #0x3f20, lsl #16

    mov x1, #4096               // Set FSEL4 to be an output.
    str w1, [x0]

    mov  x0, #0x001c          // Put the address of GPIO set and clear registers into x0 and x1
    movk x0, #0x3f20, lsl #16
    mov  x1, #0x0028
    movk x1, #0x3f20, lsl #16

    mov w2, #16               // To set pin 4

l0:
    str w2, [x0]              // Turn the LED on
    mov  w3, #0x4240          // Set up the countdown
    movk w3, #0x000f, lsl #16
l1:
    subs w3, w3, #1           // Decrement
    b.ne l1                   // Loop until 0

    str w2, [x1]              // Turn the LED off
    mov  w3, #0x4240          // Set up the countdown
    movk w3, #0x000f, lsl #16
l2:
    subs w3, w3, #1           // Decrement until 0
    b.ne l2

    b l0                      // Go back for another blink
