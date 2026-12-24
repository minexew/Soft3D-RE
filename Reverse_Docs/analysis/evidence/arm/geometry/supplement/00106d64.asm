# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00106d64
# Existing name: Fixed_ReciprocalSigned17
# Instruction count: 20
0x00106d64: mov r12,sp
0x00106d68: stmdb sp!,{r11,r12,lr,pc}
0x00106d6c: sub r11,r12,#0x4
0x00106d70: sub sp,sp,#0x8
0x00106d74: str r0,[r11,#-0x10]
0x00106d78: ldr r3,[r11,#-0x10]
0x00106d7c: cmp r3,#0x0
0x00106d80: ble 0x00106d94
0x00106d84: ldr r0,[r11,#-0x10]
0x00106d88: bl 0x00106b90
0x00106d8c: str r0,[r11,#-0x14]
0x00106d90: b 0x00106da8
0x00106d94: ldr r3,[r11,#-0x10]
0x00106d98: rsb r0,r3,#0x0
0x00106d9c: bl 0x00106b90
0x00106da0: rsb r0,r0,#0x0
0x00106da4: str r0,[r11,#-0x14]
0x00106da8: ldr r0,[r11,#-0x14]
0x00106dac: sub sp,r11,#0xc
0x00106db0: ldmia sp,{r11,sp,pc}
