# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001177b8
# Existing name: Stream_IsEnd
# Instruction count: 16
0x001177b8: mov r12,sp
0x001177bc: stmdb sp!,{r11,r12,lr,pc}
0x001177c0: sub r11,r12,#0x4
0x001177c4: sub sp,sp,#0x8
0x001177c8: str r0,[r11,#-0x10]
0x001177cc: ldr r1,[r11,#-0x10]
0x001177d0: ldr r3,[r11,#-0x10]
0x001177d4: ldr r3,[r3,#0x8]
0x001177d8: sub r2,r3,#0x1
0x001177dc: ldr r3,[r1,#0xc]
0x001177e0: cmp r3,r2
0x001177e4: movlt r3,#0x0
0x001177e8: movge r3,#0x1
0x001177ec: mov r0,r3
0x001177f0: sub sp,r11,#0xc
0x001177f4: ldmia sp,{r11,sp,pc}
