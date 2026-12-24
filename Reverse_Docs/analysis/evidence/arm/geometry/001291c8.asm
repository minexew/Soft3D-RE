# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001291c8
# Existing name: Matrix4_InvertInto
# Instruction count: 14
0x001291c8: mov r12,sp
0x001291cc: stmdb sp!,{r4,r11,r12,lr,pc}
0x001291d0: sub r11,r12,#0x4
0x001291d4: sub sp,sp,#0xc
0x001291d8: mov r4,r0
0x001291dc: str r1,[r11,#-0x18]
0x001291e0: mov r0,r4
0x001291e4: bl 0x00050ec8
0x001291e8: mov r0,r4
0x001291ec: ldr r1,[r11,#-0x18]
0x001291f0: bl 0x0011be64
0x001291f4: mov r0,r4
0x001291f8: sub sp,r11,#0x10
0x001291fc: ldmia sp,{r4,r11,sp,pc}
