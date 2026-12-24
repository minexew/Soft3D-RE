# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000114dc
# Existing name: FixedEqual
# Instruction count: 16
0x000114dc: mov r12,sp
0x000114e0: stmdb sp!,{r11,r12,lr,pc}
0x000114e4: sub r11,r12,#0x4
0x000114e8: sub sp,sp,#0x8
0x000114ec: str r0,[r11,#-0x10]
0x000114f0: str r1,[r11,#-0x14]
0x000114f4: ldr r3,[r11,#-0x10]
0x000114f8: ldr r2,[r11,#-0x14]
0x000114fc: ldr r1,[r3,#0x0]
0x00011500: ldr r3,[r2,#0x0]
0x00011504: cmp r1,r3
0x00011508: movne r3,#0x0
0x0001150c: moveq r3,#0x1
0x00011510: mov r0,r3
0x00011514: sub sp,r11,#0xc
0x00011518: ldmia sp,{r11,sp,pc}
