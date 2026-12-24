# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00061b38
# Existing name: FixedSin
# Instruction count: 12
0x00061b38: mov r12,sp
0x00061b3c: stmdb sp!,{r11,r12,lr,pc}
0x00061b40: sub r11,r12,#0x4
0x00061b44: sub sp,sp,#0x8
0x00061b48: strh r0,[r11,#-0xe]
0x00061b4c: ldrsh r0,[r11,#-0xe]
0x00061b50: bl 0x00124e78
0x00061b54: str r0,[r11,#-0x14]
0x00061b58: ldr r3,[r11,#-0x14]
0x00061b5c: mov r0,r3
0x00061b60: sub sp,r11,#0xc
0x00061b64: ldmia sp,{r11,sp,pc}
