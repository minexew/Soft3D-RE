# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00118be4
# Existing name: OutputStream_Clear
# Instruction count: 13
0x00118be4: mov r12,sp
0x00118be8: stmdb sp!,{r11,r12,lr,pc}
0x00118bec: sub r11,r12,#0x4
0x00118bf0: sub sp,sp,#0x8
0x00118bf4: str r0,[r11,#-0x10]
0x00118bf8: ldr r2,[r11,#-0x10]
0x00118bfc: mov r3,#0x0
0x00118c00: str r3,[r2,#0x8]
0x00118c04: ldr r2,[r11,#-0x10]
0x00118c08: mov r3,#0x0
0x00118c0c: str r3,[r2,#0xc]
0x00118c10: sub sp,r11,#0xc
0x00118c14: ldmia sp,{r11,sp,pc}
