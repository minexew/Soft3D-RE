# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00118ccc
# Existing name: OutputStream_Append
# Instruction count: 19
0x00118ccc: mov r12,sp
0x00118cd0: stmdb sp!,{r11,r12,lr,pc}
0x00118cd4: sub r11,r12,#0x4
0x00118cd8: sub sp,sp,#0x10
0x00118cdc: str r0,[r11,#-0x10]
0x00118ce0: str r1,[r11,#-0x14]
0x00118ce4: ldr r2,[r11,#-0x10]
0x00118ce8: ldr r3,[r11,#-0x10]
0x00118cec: ldr r3,[r3,#0x8]
0x00118cf0: sub r3,r3,#0x1
0x00118cf4: str r3,[r2,#0xc]
0x00118cf8: ldr r3,[r11,#-0x14]
0x00118cfc: ldr r2,[r11,#-0x14]
0x00118d00: ldr r0,[r11,#-0x10]
0x00118d04: ldr r1,[r3,#0x4]
0x00118d08: ldr r2,[r2,#0x8]
0x00118d0c: bl 0x00118a2c
0x00118d10: sub sp,r11,#0xc
0x00118d14: ldmia sp,{r11,sp,pc}
