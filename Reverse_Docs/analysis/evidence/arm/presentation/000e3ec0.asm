# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e3ec0
# Existing name: InkShader_SetEngine
# Instruction count: 16
0x000e3ec0: mov r12,sp
0x000e3ec4: stmdb sp!,{r11,r12,lr,pc}
0x000e3ec8: sub r11,r12,#0x4
0x000e3ecc: sub sp,sp,#0x8
0x000e3ed0: str r0,[r11,#-0x10]
0x000e3ed4: str r1,[r11,#-0x14]
0x000e3ed8: ldr r3,[r11,#-0x10]
0x000e3edc: add r0,r3,#0x2c
0x000e3ee0: ldr r1,[r11,#-0x14]
0x000e3ee4: bl 0x0000f350
0x000e3ee8: ldr r3,[r11,#-0x10]
0x000e3eec: add r0,r3,#0x14
0x000e3ef0: ldr r1,[r11,#-0x14]
0x000e3ef4: bl 0x0000f350
0x000e3ef8: sub sp,r11,#0xc
0x000e3efc: ldmia sp,{r11,sp,pc}
