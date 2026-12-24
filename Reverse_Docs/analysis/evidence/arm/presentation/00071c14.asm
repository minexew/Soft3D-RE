# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00071c14
# Existing name: Raster_SetShaderEnabled
# Instruction count: 19
0x00071c14: mov r12,sp
0x00071c18: stmdb sp!,{r11,r12,lr,pc}
0x00071c1c: sub r11,r12,#0x4
0x00071c20: sub sp,sp,#0x8
0x00071c24: str r0,[r11,#-0x10]
0x00071c28: str r1,[r11,#-0x14]
0x00071c2c: ldr r1,[r11,#-0x10]
0x00071c30: mov r3,#0x1a80
0x00071c34: add r3,r3,#0x8
0x00071c38: ldr r2,[r11,#-0x14]
0x00071c3c: str r2,[r1,r3]
0x00071c40: ldr r2,[r11,#-0x10]
0x00071c44: mov r3,#0x1a40
0x00071c48: add r3,r3,#0x3c
0x00071c4c: ldr r0,[r2,r3]
0x00071c50: ldr r1,[r11,#-0x14]
0x00071c54: bl 0x000aec50
0x00071c58: sub sp,r11,#0xc
0x00071c5c: ldmia sp,{r11,sp,pc}
