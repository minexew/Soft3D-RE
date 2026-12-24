# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001145c8
# Existing name: GetAudioDataPcmSampleCount
# Instruction count: 10
0x001145c8: mov r12,sp
0x001145cc: stmdb sp!,{r11,r12,lr,pc}
0x001145d0: sub r11,r12,#0x4
0x001145d4: sub sp,sp,#0x8
0x001145d8: str r0,[r11,#-0x10]
0x001145dc: ldr r3,[r11,#-0x10]
0x001145e0: ldr r3,[r3,#0x12c]
0x001145e4: mov r0,r3
0x001145e8: sub sp,r11,#0xc
0x001145ec: ldmia sp,{r11,sp,pc}
