# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00117c08
# Existing name: InputDataStream_CtorDefault
# Instruction count: 14
0x00117c08: mov r12,sp
0x00117c0c: stmdb sp!,{r11,r12,lr,pc}
0x00117c10: sub r11,r12,#0x4
0x00117c14: sub sp,sp,#0x8
0x00117c18: str r0,[r11,#-0x10]
0x00117c1c: ldr r0,[r11,#-0x10]
0x00117c20: bl 0x00117984
0x00117c24: ldr r2,[r11,#-0x10]
0x00117c28: ldr r3,[0x117c40]
0x00117c2c: str r3,[r2,#0x0]
0x00117c30: ldr r3,[r11,#-0x10]
0x00117c34: mov r0,r3
0x00117c38: sub sp,r11,#0xc
0x00117c3c: ldmia sp,{r11,sp,pc}
