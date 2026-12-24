# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0009a29c
# Existing name: Random_Next
# Instruction count: 29
0x0009a29c: mov r12,sp
0x0009a2a0: stmdb sp!,{r11,r12,lr,pc}
0x0009a2a4: sub r11,r12,#0x4
0x0009a2a8: sub sp,sp,#0x8
0x0009a2ac: str r0,[r11,#-0x10]
0x0009a2b0: ldr r1,[r11,#-0x10]
0x0009a2b4: ldr r3,[r11,#-0x10]
0x0009a2b8: ldr r2,[r3,#0x0]
0x0009a2bc: mov r3,r2
0x0009a2c0: mov r3,r3, lsl #0x1
0x0009a2c4: add r3,r3,r2
0x0009a2c8: mov r3,r3, lsl #0x2
0x0009a2cc: add r3,r3,r2
0x0009a2d0: mov r3,r3, lsl #0x4
0x0009a2d4: add r3,r3,r2
0x0009a2d8: mov r3,r3, lsl #0x8
0x0009a2dc: rsb r3,r2,r3
0x0009a2e0: mov r3,r3, lsl #0x2
0x0009a2e4: add r3,r3,r2
0x0009a2e8: add r3,r3,#0x268000
0x0009a2ec: add r3,r3,#0x1ec0
0x0009a2f0: add r3,r3,#0x3
0x0009a2f4: str r3,[r1,#0x0]
0x0009a2f8: mov r3,r3, asr #0x10
0x0009a2fc: mov r3,r3, lsl #0x11
0x0009a300: mov r3,r3, lsr #0x11
0x0009a304: mov r0,r3
0x0009a308: sub sp,r11,#0xc
0x0009a30c: ldmia sp,{r11,sp,pc}
