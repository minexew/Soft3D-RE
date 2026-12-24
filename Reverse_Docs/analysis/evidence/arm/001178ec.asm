# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001178ec
# Existing name: InputStream_CtorFromMemory
# Instruction count: 18
0x001178ec: mov r12,sp
0x001178f0: stmdb sp!,{r11,r12,lr,pc}
0x001178f4: sub r11,r12,#0x4
0x001178f8: sub sp,sp,#0x10
0x001178fc: str r0,[r11,#-0x10]
0x00117900: str r1,[r11,#-0x14]
0x00117904: str r2,[r11,#-0x18]
0x00117908: ldr r0,[r11,#-0x10]
0x0011790c: ldr r1,[r11,#-0x14]
0x00117910: ldr r2,[r11,#-0x18]
0x00117914: bl 0x001174b8
0x00117918: ldr r2,[r11,#-0x10]
0x0011791c: ldr r3,[0x117934]
0x00117920: str r3,[r2,#0x0]
0x00117924: ldr r3,[r11,#-0x10]
0x00117928: mov r0,r3
0x0011792c: sub sp,r11,#0xc
0x00117930: ldmia sp,{r11,sp,pc}
