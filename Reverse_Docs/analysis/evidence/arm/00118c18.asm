# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00118c18
# Existing name: OutputStream_Assign
# Instruction count: 18
0x00118c18: mov r12,sp
0x00118c1c: stmdb sp!,{r11,r12,lr,pc}
0x00118c20: sub r11,r12,#0x4
0x00118c24: sub sp,sp,#0x8
0x00118c28: str r0,[r11,#-0x10]
0x00118c2c: str r1,[r11,#-0x14]
0x00118c30: ldr r0,[r11,#-0x10]
0x00118c34: bl 0x00118be4
0x00118c38: ldr r3,[r11,#-0x14]
0x00118c3c: ldr r2,[r11,#-0x14]
0x00118c40: ldr r0,[r11,#-0x10]
0x00118c44: ldr r1,[r3,#0x4]
0x00118c48: ldr r2,[r2,#0x8]
0x00118c4c: bl 0x00118a2c
0x00118c50: ldr r3,[r11,#-0x10]
0x00118c54: mov r0,r3
0x00118c58: sub sp,r11,#0xc
0x00118c5c: ldmia sp,{r11,sp,pc}
