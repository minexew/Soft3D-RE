# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e39ac
# Existing name: InkShader_Reset
# Instruction count: 13
0x000e39ac: mov r12,sp
0x000e39b0: stmdb sp!,{r11,r12,lr,pc}
0x000e39b4: sub r11,r12,#0x4
0x000e39b8: sub sp,sp,#0x8
0x000e39bc: str r0,[r11,#-0x10]
0x000e39c0: ldr r2,[r11,#-0x10]
0x000e39c4: mov r3,#0x0
0x000e39c8: str r3,[r2,#0x1c]
0x000e39cc: ldr r2,[r11,#-0x10]
0x000e39d0: mov r3,#0x0
0x000e39d4: str r3,[r2,#0x20]
0x000e39d8: sub sp,r11,#0xc
0x000e39dc: ldmia sp,{r11,sp,pc}
