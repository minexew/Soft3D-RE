# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00061ca0
# Existing name: FixedVec2_Dot
# Instruction count: 27
0x00061ca0: mov r12,sp
0x00061ca4: stmdb sp!,{r4,r11,r12,lr,pc}
0x00061ca8: sub r11,r12,#0x4
0x00061cac: sub sp,sp,#0x1c
0x00061cb0: str r0,[r11,#-0x18]
0x00061cb4: str r1,[r11,#-0x1c]
0x00061cb8: ldr r0,[r11,#-0x18]
0x00061cbc: ldr r1,[r11,#-0x1c]
0x00061cc0: bl 0x00011158
0x00061cc4: str r0,[r11,#-0x24]
0x00061cc8: sub r4,r11,#0x24
0x00061ccc: ldr r3,[r11,#-0x18]
0x00061cd0: add r0,r3,#0x4
0x00061cd4: ldr r3,[r11,#-0x1c]
0x00061cd8: add r3,r3,#0x4
0x00061cdc: mov r1,r3
0x00061ce0: bl 0x00011158
0x00061ce4: str r0,[r11,#-0x28]
0x00061ce8: sub r3,r11,#0x28
0x00061cec: mov r0,r4
0x00061cf0: mov r1,r3
0x00061cf4: bl 0x000111e4
0x00061cf8: str r0,[r11,#-0x20]
0x00061cfc: ldr r3,[r11,#-0x20]
0x00061d00: mov r0,r3
0x00061d04: sub sp,r11,#0x10
0x00061d08: ldmia sp,{r4,r11,sp,pc}
