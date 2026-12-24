# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0001de6c
# Existing name: FixedLess
# Instruction count: 16
0x0001de6c: mov r12,sp
0x0001de70: stmdb sp!,{r11,r12,lr,pc}
0x0001de74: sub r11,r12,#0x4
0x0001de78: sub sp,sp,#0x8
0x0001de7c: str r0,[r11,#-0x10]
0x0001de80: str r1,[r11,#-0x14]
0x0001de84: ldr r3,[r11,#-0x10]
0x0001de88: ldr r2,[r11,#-0x14]
0x0001de8c: ldr r1,[r3,#0x0]
0x0001de90: ldr r3,[r2,#0x0]
0x0001de94: cmp r1,r3
0x0001de98: movge r3,#0x0
0x0001de9c: movlt r3,#0x1
0x0001dea0: mov r0,r3
0x0001dea4: sub sp,r11,#0xc
0x0001dea8: ldmia sp,{r11,sp,pc}
