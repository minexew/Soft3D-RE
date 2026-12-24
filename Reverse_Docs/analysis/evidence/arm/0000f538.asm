# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0000f538
# Existing name: TextureRes_SetEngine
# Instruction count: 15
0x0000f538: mov r12,sp
0x0000f53c: stmdb sp!,{r11,r12,lr,pc}
0x0000f540: sub r11,r12,#0x4
0x0000f544: sub sp,sp,#0x8
0x0000f548: str r0,[r11,#-0x10]
0x0000f54c: str r1,[r11,#-0x14]
0x0000f550: ldr r3,[r11,#-0x10]
0x0000f554: add r0,r3,#0x12c
0x0000f558: ldr r1,[r11,#-0x14]
0x0000f55c: bl 0x0000f574
0x0000f560: ldr r0,[r11,#-0x10]
0x0000f564: ldr r1,[r11,#-0x14]
0x0000f568: bl 0x0000f3d4
0x0000f56c: sub sp,r11,#0xc
0x0000f570: ldmia sp,{r11,sp,pc}
