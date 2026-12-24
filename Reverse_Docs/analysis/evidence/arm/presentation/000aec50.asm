# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000aec50
# Existing name: BasicShader_SetEnabled
# Instruction count: 18
0x000aec50: mov r12,sp
0x000aec54: stmdb sp!,{r11,r12,lr,pc}
0x000aec58: sub r11,r12,#0x4
0x000aec5c: sub sp,sp,#0x8
0x000aec60: str r0,[r11,#-0x10]
0x000aec64: str r1,[r11,#-0x14]
0x000aec68: ldr r2,[r11,#-0x10]
0x000aec6c: ldr r3,[r11,#-0x14]
0x000aec70: str r3,[r2,#0x10]
0x000aec74: ldr r3,[r11,#-0x10]
0x000aec78: ldr r3,[r3,#0x10]
0x000aec7c: cmp r3,#0x0
0x000aec80: bne 0x000aec90
0x000aec84: ldr r2,[r11,#-0x10]
0x000aec88: mov r3,#0x1
0x000aec8c: str r3,[r2,#0x10]
0x000aec90: sub sp,r11,#0xc
0x000aec94: ldmia sp,{r11,sp,pc}
