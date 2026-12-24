# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00119e68
# Existing name: OutputDataStream_CtorDefault
# Instruction count: 14
0x00119e68: mov r12,sp
0x00119e6c: stmdb sp!,{r11,r12,lr,pc}
0x00119e70: sub r11,r12,#0x4
0x00119e74: sub sp,sp,#0x8
0x00119e78: str r0,[r11,#-0x10]
0x00119e7c: ldr r0,[r11,#-0x10]
0x00119e80: bl 0x0011885c
0x00119e84: ldr r2,[r11,#-0x10]
0x00119e88: ldr r3,[0x119ea0]
0x00119e8c: str r3,[r2,#0x0]
0x00119e90: ldr r3,[r11,#-0x10]
0x00119e94: mov r0,r3
0x00119e98: sub sp,r11,#0xc
0x00119e9c: ldmia sp,{r11,sp,pc}
