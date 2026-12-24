# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001069a8
# Existing name: Fixed_ReciprocalSigned16
# Instruction count: 20
0x001069a8: mov r12,sp
0x001069ac: stmdb sp!,{r11,r12,lr,pc}
0x001069b0: sub r11,r12,#0x4
0x001069b4: sub sp,sp,#0x8
0x001069b8: str r0,[r11,#-0x10]
0x001069bc: ldr r3,[r11,#-0x10]
0x001069c0: cmp r3,#0x0
0x001069c4: ble 0x001069d8
0x001069c8: ldr r0,[r11,#-0x10]
0x001069cc: bl 0x001069f8
0x001069d0: str r0,[r11,#-0x14]
0x001069d4: b 0x001069ec
0x001069d8: ldr r3,[r11,#-0x10]
0x001069dc: rsb r0,r3,#0x0
0x001069e0: bl 0x001069f8
0x001069e4: rsb r0,r0,#0x0
0x001069e8: str r0,[r11,#-0x14]
0x001069ec: ldr r0,[r11,#-0x14]
0x001069f0: sub sp,r11,#0xc
0x001069f4: ldmia sp,{r11,sp,pc}
