# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000119ac
# Existing name: MsgReceiverInterface_ProcessMessages
# Instruction count: 7
0x000119ac: mov r12,sp
0x000119b0: stmdb sp!,{r11,r12,lr,pc}
0x000119b4: sub r11,r12,#0x4
0x000119b8: sub sp,sp,#0x8
0x000119bc: str r0,[r11,#-0x10]
0x000119c0: sub sp,r11,#0xc
0x000119c4: ldmia sp,{r11,sp,pc}
