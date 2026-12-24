# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00117984
# Existing name: InputStream_CtorDefault
# Instruction count: 14
0x00117984: mov r12,sp
0x00117988: stmdb sp!,{r11,r12,lr,pc}
0x0011798c: sub r11,r12,#0x4
0x00117990: sub sp,sp,#0x8
0x00117994: str r0,[r11,#-0x10]
0x00117998: ldr r0,[r11,#-0x10]
0x0011799c: bl 0x001171e8
0x001179a0: ldr r2,[r11,#-0x10]
0x001179a4: ldr r3,[0x1179bc]
0x001179a8: str r3,[r2,#0x0]
0x001179ac: ldr r3,[r11,#-0x10]
0x001179b0: mov r0,r3
0x001179b4: sub sp,r11,#0xc
0x001179b8: ldmia sp,{r11,sp,pc}
