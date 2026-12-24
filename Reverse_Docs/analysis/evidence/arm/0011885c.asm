# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0011885c
# Existing name: OutputStream_CtorDefault
# Instruction count: 17
0x0011885c: mov r12,sp
0x00118860: stmdb sp!,{r11,r12,lr,pc}
0x00118864: sub r11,r12,#0x4
0x00118868: sub sp,sp,#0x8
0x0011886c: str r0,[r11,#-0x10]
0x00118870: ldr r0,[r11,#-0x10]
0x00118874: bl 0x001171e8
0x00118878: ldr r2,[r11,#-0x10]
0x0011887c: ldr r3,[0x1188a0]
0x00118880: str r3,[r2,#0x0]
0x00118884: ldr r2,[r11,#-0x10]
0x00118888: mov r3,#0x0
0x0011888c: str r3,[r2,#0x10]
0x00118890: ldr r3,[r11,#-0x10]
0x00118894: mov r0,r3
0x00118898: sub sp,r11,#0xc
0x0011889c: ldmia sp,{r11,sp,pc}
