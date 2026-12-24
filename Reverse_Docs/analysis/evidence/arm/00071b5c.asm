# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00071b5c
# Existing name: OpenGameResourceArchive
# Instruction count: 13
0x00071b5c: mov r12,sp
0x00071b60: stmdb sp!,{r11,r12,lr,pc}
0x00071b64: sub r11,r12,#0x4
0x00071b68: sub sp,sp,#0x8
0x00071b6c: str r0,[r11,#-0x10]
0x00071b70: str r1,[r11,#-0x14]
0x00071b74: ldr r3,[r11,#-0x10]
0x00071b78: add r0,r3,#0x28
0x00071b7c: ldr r1,[r11,#-0x14]
0x00071b80: mov r2,#0x0
0x00071b84: bl 0x0009fbd8
0x00071b88: sub sp,r11,#0xc
0x00071b8c: ldmia sp,{r11,sp,pc}
