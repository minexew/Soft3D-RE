# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001171e8
# Existing name: Stream_CtorDefault
# Instruction count: 21
0x001171e8: mov r12,sp
0x001171ec: stmdb sp!,{r11,r12,lr,pc}
0x001171f0: sub r11,r12,#0x4
0x001171f4: sub sp,sp,#0x8
0x001171f8: str r0,[r11,#-0x10]
0x001171fc: ldr r2,[r11,#-0x10]
0x00117200: ldr r3,[0x11723c]
0x00117204: str r3,[r2,#0x0]
0x00117208: ldr r2,[r11,#-0x10]
0x0011720c: mov r3,#0x0
0x00117210: str r3,[r2,#0x4]
0x00117214: ldr r2,[r11,#-0x10]
0x00117218: mov r3,#0x0
0x0011721c: str r3,[r2,#0x8]
0x00117220: ldr r2,[r11,#-0x10]
0x00117224: mov r3,#0x0
0x00117228: str r3,[r2,#0xc]
0x0011722c: ldr r3,[r11,#-0x10]
0x00117230: mov r0,r3
0x00117234: sub sp,r11,#0xc
0x00117238: ldmia sp,{r11,sp,pc}
