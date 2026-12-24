# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00061af4
# Existing name: FixedCosLookup
# Instruction count: 17
0x00061af4: mov r12,sp
0x00061af8: stmdb sp!,{r11,r12,lr,pc}
0x00061afc: sub r11,r12,#0x4
0x00061b00: sub sp,sp,#0x8
0x00061b04: strh r0,[r11,#-0xe]
0x00061b08: ldrh r3,[r11,#-0xe]
0x00061b0c: add r3,r3,#0x800
0x00061b10: mov r3,r3, lsl #0x13
0x00061b14: mov r3,r3, lsr #0x13
0x00061b18: mov r3,r3, lsl #0x10
0x00061b1c: mov r0,r3, asr #0x10
0x00061b20: bl 0x00124e78
0x00061b24: str r0,[r11,#-0x14]
0x00061b28: ldr r3,[r11,#-0x14]
0x00061b2c: mov r0,r3
0x00061b30: sub sp,r11,#0xc
0x00061b34: ldmia sp,{r11,sp,pc}
