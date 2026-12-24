# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000ab69c
# Existing name: TellIoFile
# Instruction count: 20
0x000ab69c: mov r12,sp
0x000ab6a0: stmdb sp!,{r11,r12,lr,pc}
0x000ab6a4: sub r11,r12,#0x4
0x000ab6a8: sub sp,sp,#0x10
0x000ab6ac: str r0,[r11,#-0x10]
0x000ab6b0: ldr r3,[r11,#-0x10]
0x000ab6b4: ldr r3,[r3,#0x8]
0x000ab6b8: str r3,[r11,#-0x14]
0x000ab6bc: mov r3,#0x0
0x000ab6c0: str r3,[r11,#-0x18]
0x000ab6c4: ldr r3,[r11,#-0x14]
0x000ab6c8: add r0,r3,#0x4
0x000ab6cc: sub r3,r11,#0x18
0x000ab6d0: mov r1,#0x2
0x000ab6d4: mov r2,r3
0x000ab6d8: bl 0x0013a0b4
0x000ab6dc: ldr r3,[r11,#-0x18]
0x000ab6e0: mov r0,r3
0x000ab6e4: sub sp,r11,#0xc
0x000ab6e8: ldmia sp,{r11,sp,pc}
