# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000dbf3c
# Existing name: Things_StartDestruction
# Instruction count: 21
0x000dbf3c: mov r12,sp
0x000dbf40: stmdb sp!,{r11,r12,lr,pc}
0x000dbf44: sub r11,r12,#0x4
0x000dbf48: sub sp,sp,#0x8
0x000dbf4c: str r0,[r11,#-0x10]
0x000dbf50: mov r3,r1
0x000dbf54: strh r3,[r11,#-0x12]
0x000dbf58: ldr r2,[r11,#-0x10]
0x000dbf5c: mov r3,#0x1
0x000dbf60: str r3,[r2,#0x66c]
0x000dbf64: ldr r1,[r11,#-0x10]
0x000dbf68: mov r2,#0x670
0x000dbf6c: ldrh r3,[r11,#-0x12]
0x000dbf70: strh r3,[r1,r2]
0x000dbf74: ldr r1,[r11,#-0x10]
0x000dbf78: mov r3,#0x670
0x000dbf7c: add r3,r3,#0x2
0x000dbf80: mov r2,#0x0
0x000dbf84: strh r2,[r1,r3]
0x000dbf88: sub sp,r11,#0xc
0x000dbf8c: ldmia sp,{r11,sp,pc}
