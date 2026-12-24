# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00032c24
# Existing name: PlayerStateSet_GetInitialState
# Instruction count: 11
0x00032c24: mov r12,sp
0x00032c28: stmdb sp!,{r11,r12,lr,pc}
0x00032c2c: sub r11,r12,#0x4
0x00032c30: sub sp,sp,#0x8
0x00032c34: str r0,[r11,#-0x10]
0x00032c38: str r1,[r11,#-0x14]
0x00032c3c: ldr r3,[r11,#-0x10]
0x00032c40: ldr r3,[r3,#0x4]
0x00032c44: mov r0,r3
0x00032c48: sub sp,r11,#0xc
0x00032c4c: ldmia sp,{r11,sp,pc}
