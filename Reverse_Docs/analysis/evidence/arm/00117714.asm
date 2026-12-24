# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00117714
# Existing name: Stream_GetData
# Instruction count: 10
0x00117714: mov r12,sp
0x00117718: stmdb sp!,{r11,r12,lr,pc}
0x0011771c: sub r11,r12,#0x4
0x00117720: sub sp,sp,#0x8
0x00117724: str r0,[r11,#-0x10]
0x00117728: ldr r3,[r11,#-0x10]
0x0011772c: ldr r3,[r3,#0x4]
0x00117730: mov r0,r3
0x00117734: sub sp,r11,#0xc
0x00117738: ldmia sp,{r11,sp,pc}
