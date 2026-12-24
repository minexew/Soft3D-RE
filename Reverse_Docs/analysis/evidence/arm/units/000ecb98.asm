# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000ecb98
# Existing name: MsgReceiver_Ctor
# Instruction count: 17
0x000ecb98: mov r12,sp
0x000ecb9c: stmdb sp!,{r11,r12,lr,pc}
0x000ecba0: sub r11,r12,#0x4
0x000ecba4: sub sp,sp,#0x8
0x000ecba8: str r0,[r11,#-0x10]
0x000ecbac: ldr r0,[r11,#-0x10]
0x000ecbb0: bl 0x00026c40
0x000ecbb4: ldr r2,[r11,#-0x10]
0x000ecbb8: ldr r3,[0xecbdc]
0x000ecbbc: str r3,[r2,#0x0]
0x000ecbc0: ldr r2,[r11,#-0x10]
0x000ecbc4: mov r3,#0x0
0x000ecbc8: str r3,[r2,#0xf4]
0x000ecbcc: ldr r3,[r11,#-0x10]
0x000ecbd0: mov r0,r3
0x000ecbd4: sub sp,r11,#0xc
0x000ecbd8: ldmia sp,{r11,sp,pc}
