# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0000f3d4
# Existing name: Resource_SetEngine
# Instruction count: 19
0x0000f3d4: mov r12,sp
0x0000f3d8: stmdb sp!,{r11,r12,lr,pc}
0x0000f3dc: sub r11,r12,#0x4
0x0000f3e0: sub sp,sp,#0x8
0x0000f3e4: str r0,[r11,#-0x10]
0x0000f3e8: str r1,[r11,#-0x14]
0x0000f3ec: ldr r3,[r11,#-0x10]
0x0000f3f0: add r0,r3,#0x8
0x0000f3f4: ldr r1,[r11,#-0x14]
0x0000f3f8: bl 0x0000f350
0x0000f3fc: ldr r3,[r11,#-0x10]
0x0000f400: add r0,r3,#0x14
0x0000f404: ldr r1,[r11,#-0x14]
0x0000f408: bl 0x0009b3ac
0x0000f40c: ldr r0,[r11,#-0x10]
0x0000f410: ldr r1,[r11,#-0x14]
0x0000f414: bl 0x0000f350
0x0000f418: sub sp,r11,#0xc
0x0000f41c: ldmia sp,{r11,sp,pc}
