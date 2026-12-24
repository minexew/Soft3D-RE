# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00061ac4
# Existing name: FixedCos
# Instruction count: 12
0x00061ac4: mov r12,sp
0x00061ac8: stmdb sp!,{r11,r12,lr,pc}
0x00061acc: sub r11,r12,#0x4
0x00061ad0: sub sp,sp,#0x8
0x00061ad4: strh r0,[r11,#-0xe]
0x00061ad8: ldrsh r0,[r11,#-0xe]
0x00061adc: bl 0x00061af4
0x00061ae0: str r0,[r11,#-0x14]
0x00061ae4: ldr r3,[r11,#-0x14]
0x00061ae8: mov r0,r3
0x00061aec: sub sp,r11,#0xc
0x00061af0: ldmia sp,{r11,sp,pc}
