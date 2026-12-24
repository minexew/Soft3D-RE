# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000119c8
# Existing name: MsgReceiverInterface_GetMsgReceiver
# Instruction count: 8
0x000119c8: mov r12,sp
0x000119cc: stmdb sp!,{r11,r12,lr,pc}
0x000119d0: sub r11,r12,#0x4
0x000119d4: sub sp,sp,#0x8
0x000119d8: str r0,[r11,#-0x10]
0x000119dc: mov r0,#0x0
0x000119e0: sub sp,r11,#0xc
0x000119e4: ldmia sp,{r11,sp,pc}
