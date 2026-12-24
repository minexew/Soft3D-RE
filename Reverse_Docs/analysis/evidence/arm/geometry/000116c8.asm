# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000116c8
# Existing name: FixedNegate
# Instruction count: 16
0x000116c8: mov r12,sp
0x000116cc: stmdb sp!,{r11,r12,lr,pc}
0x000116d0: sub r11,r12,#0x4
0x000116d4: sub sp,sp,#0x8
0x000116d8: str r0,[r11,#-0x10]
0x000116dc: sub r0,r11,#0x14
0x000116e0: ldr r3,[r11,#-0x10]
0x000116e4: ldr r3,[r3,#0x0]
0x000116e8: rsb r3,r3,#0x0
0x000116ec: mov r1,r3
0x000116f0: mov r2,#0x0
0x000116f4: bl 0x00010d98
0x000116f8: ldr r3,[r11,#-0x14]
0x000116fc: mov r0,r3
0x00011700: sub sp,r11,#0xc
0x00011704: ldmia sp,{r11,sp,pc}
