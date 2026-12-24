# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00032194
# Existing name: PlayerStateSet_RegisterState
# Instruction count: 17
0x00032194: mov r12,sp
0x00032198: stmdb sp!,{r11,r12,lr,pc}
0x0003219c: sub r11,r12,#0x4
0x000321a0: sub sp,sp,#0x10
0x000321a4: str r0,[r11,#-0x10]
0x000321a8: str r1,[r11,#-0x14]
0x000321ac: str r2,[r11,#-0x18]
0x000321b0: ldr r2,[r11,#-0x10]
0x000321b4: ldr r3,[r11,#-0x14]
0x000321b8: mov r1,#0x4
0x000321bc: mov r3,r3, lsl #0x2
0x000321c0: add r3,r3,r2
0x000321c4: add r2,r3,r1
0x000321c8: ldr r3,[r11,#-0x18]
0x000321cc: str r3,[r2,#0x0]
0x000321d0: sub sp,r11,#0xc
0x000321d4: ldmia sp,{r11,sp,pc}
