# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00117b34
# Existing name: InputDataStream_CtorFromMemory
# Instruction count: 18
0x00117b34: mov r12,sp
0x00117b38: stmdb sp!,{r11,r12,lr,pc}
0x00117b3c: sub r11,r12,#0x4
0x00117b40: sub sp,sp,#0x10
0x00117b44: str r0,[r11,#-0x10]
0x00117b48: str r1,[r11,#-0x14]
0x00117b4c: str r2,[r11,#-0x18]
0x00117b50: ldr r0,[r11,#-0x10]
0x00117b54: ldr r1,[r11,#-0x14]
0x00117b58: ldr r2,[r11,#-0x18]
0x00117b5c: bl 0x001178ec
0x00117b60: ldr r2,[r11,#-0x10]
0x00117b64: ldr r3,[0x117b7c]
0x00117b68: str r3,[r2,#0x0]
0x00117b6c: ldr r3,[r11,#-0x10]
0x00117b70: mov r0,r3
0x00117b74: sub sp,r11,#0xc
0x00117b78: ldmia sp,{r11,sp,pc}
