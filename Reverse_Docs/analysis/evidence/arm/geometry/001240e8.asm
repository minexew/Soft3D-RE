# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001240e8
# Existing name: FixedTanDuplicate
# Instruction count: 12
0x001240e8: mov r12,sp
0x001240ec: stmdb sp!,{r11,r12,lr,pc}
0x001240f0: sub r11,r12,#0x4
0x001240f4: sub sp,sp,#0x8
0x001240f8: strh r0,[r11,#-0xe]
0x001240fc: ldrsh r0,[r11,#-0xe]
0x00124100: bl 0x00124fb0
0x00124104: str r0,[r11,#-0x14]
0x00124108: ldr r3,[r11,#-0x14]
0x0012410c: mov r0,r3
0x00124110: sub sp,r11,#0xc
0x00124114: ldmia sp,{r11,sp,pc}
