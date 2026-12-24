# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e3414
# Existing name: FadeShader_IsCompleted
# Instruction count: 13
0x000e3414: mov r12,sp
0x000e3418: stmdb sp!,{r11,r12,lr,pc}
0x000e341c: sub r11,r12,#0x4
0x000e3420: sub sp,sp,#0x8
0x000e3424: str r0,[r11,#-0x10]
0x000e3428: ldr r3,[r11,#-0x10]
0x000e342c: ldr r3,[r3,#0x24]
0x000e3430: cmp r3,#0x0
0x000e3434: moveq r3,#0x0
0x000e3438: movne r3,#0x1
0x000e343c: mov r0,r3
0x000e3440: sub sp,r11,#0xc
0x000e3444: ldmia sp,{r11,sp,pc}
