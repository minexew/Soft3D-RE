# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e3448
# Existing name: FadeShader_IsActive
# Instruction count: 13
0x000e3448: mov r12,sp
0x000e344c: stmdb sp!,{r11,r12,lr,pc}
0x000e3450: sub r11,r12,#0x4
0x000e3454: sub sp,sp,#0x8
0x000e3458: str r0,[r11,#-0x10]
0x000e345c: ldr r3,[r11,#-0x10]
0x000e3460: ldr r3,[r3,#0x20]
0x000e3464: cmp r3,#0x0
0x000e3468: moveq r3,#0x0
0x000e346c: movne r3,#0x1
0x000e3470: mov r0,r3
0x000e3474: sub sp,r11,#0xc
0x000e3478: ldmia sp,{r11,sp,pc}
