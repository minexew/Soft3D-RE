# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0012968c
# Existing name: FixedVec2_SquaredLength
# Instruction count: 26
0x0012968c: mov r12,sp
0x00129690: stmdb sp!,{r4,r11,r12,lr,pc}
0x00129694: sub r11,r12,#0x4
0x00129698: sub sp,sp,#0x14
0x0012969c: str r0,[r11,#-0x18]
0x001296a0: ldr r0,[r11,#-0x18]
0x001296a4: ldr r1,[r11,#-0x18]
0x001296a8: bl 0x00011158
0x001296ac: str r0,[r11,#-0x20]
0x001296b0: sub r4,r11,#0x20
0x001296b4: ldr r3,[r11,#-0x18]
0x001296b8: add r0,r3,#0x4
0x001296bc: ldr r3,[r11,#-0x18]
0x001296c0: add r3,r3,#0x4
0x001296c4: mov r1,r3
0x001296c8: bl 0x00011158
0x001296cc: str r0,[r11,#-0x24]
0x001296d0: sub r3,r11,#0x24
0x001296d4: mov r0,r4
0x001296d8: mov r1,r3
0x001296dc: bl 0x000111e4
0x001296e0: str r0,[r11,#-0x1c]
0x001296e4: ldr r3,[r11,#-0x1c]
0x001296e8: mov r0,r3
0x001296ec: sub sp,r11,#0x10
0x001296f0: ldmia sp,{r4,r11,sp,pc}
