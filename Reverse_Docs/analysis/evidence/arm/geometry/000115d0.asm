# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000115d0
# Existing name: FixedAbsValue
# Instruction count: 14
0x000115d0: mov r12,sp
0x000115d4: stmdb sp!,{r6,r7,r11,r12,lr,pc}
0x000115d8: sub r11,r12,#0x4
0x000115dc: sub sp,sp,#0x8
0x000115e0: str r0,[r11,#-0x18]
0x000115e4: ldr r6,[r11,#-0x18]
0x000115e8: movs r7,r6, asr #0x1f
0x000115ec: eorne r6,r6,r7
0x000115f0: subne r6,r6,r7
0x000115f4: str r6,[r11,#-0x1c]
0x000115f8: ldr r3,[r11,#-0x1c]
0x000115fc: mov r0,r3
0x00011600: sub sp,r11,#0x14
0x00011604: ldmia sp,{r6,r7,r11,sp,pc}
