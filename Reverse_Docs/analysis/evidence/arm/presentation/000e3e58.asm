# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e3e58
# Existing name: InkShader_IsCompleted
# Instruction count: 13
0x000e3e58: mov r12,sp
0x000e3e5c: stmdb sp!,{r11,r12,lr,pc}
0x000e3e60: sub r11,r12,#0x4
0x000e3e64: sub sp,sp,#0x8
0x000e3e68: str r0,[r11,#-0x10]
0x000e3e6c: ldr r3,[r11,#-0x10]
0x000e3e70: ldr r3,[r3,#0x20]
0x000e3e74: cmp r3,#0x0
0x000e3e78: moveq r3,#0x0
0x000e3e7c: movne r3,#0x1
0x000e3e80: mov r0,r3
0x000e3e84: sub sp,r11,#0xc
0x000e3e88: ldmia sp,{r11,sp,pc}
