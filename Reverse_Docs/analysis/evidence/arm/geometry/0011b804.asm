# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0011b804
# Existing name: Matrix2x2_Determinant
# Instruction count: 28
0x0011b804: mov r12,sp
0x0011b808: stmdb sp!,{r4,r11,r12,lr,pc}
0x0011b80c: sub r11,r12,#0x4
0x0011b810: sub sp,sp,#0x24
0x0011b814: str r0,[r11,#-0x18]
0x0011b818: str r1,[r11,#-0x1c]
0x0011b81c: str r2,[r11,#-0x20]
0x0011b820: str r3,[r11,#-0x24]
0x0011b824: sub r0,r11,#0x18
0x0011b828: sub r3,r11,#0x24
0x0011b82c: mov r1,r3
0x0011b830: bl 0x00011158
0x0011b834: str r0,[r11,#-0x2c]
0x0011b838: sub r4,r11,#0x2c
0x0011b83c: sub r0,r11,#0x1c
0x0011b840: sub r3,r11,#0x20
0x0011b844: mov r1,r3
0x0011b848: bl 0x00011158
0x0011b84c: str r0,[r11,#-0x30]
0x0011b850: sub r3,r11,#0x30
0x0011b854: mov r0,r4
0x0011b858: mov r1,r3
0x0011b85c: bl 0x00011608
0x0011b860: str r0,[r11,#-0x28]
0x0011b864: ldr r3,[r11,#-0x28]
0x0011b868: mov r0,r3
0x0011b86c: sub sp,r11,#0x10
0x0011b870: ldmia sp,{r4,r11,sp,pc}
