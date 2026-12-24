# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00036f14
# Existing name: State_Player_Register
# Instruction count: 20
0x00036f14: mov r12,sp
0x00036f18: stmdb sp!,{r11,r12,lr,pc}
0x00036f1c: sub r11,r12,#0x4
0x00036f20: sub sp,sp,#0x8
0x00036f24: str r0,[r11,#-0x10]
0x00036f28: str r1,[r11,#-0x14]
0x00036f2c: ldr r3,[r11,#-0x14]
0x00036f30: mov r2,#0x8
0x00036f34: ldr r3,[r3,#0x0]
0x00036f38: add r3,r2,r3
0x00036f3c: ldr r3,[r3,#0x0]
0x00036f40: ldr r0,[r11,#-0x14]
0x00036f44: mov r1,#0x0
0x00036f48: ldr r2,[r11,#-0x10]
0x00036f4c: blx r3
0x00036f50: ldr r2,[r11,#-0x10]
0x00036f54: mov r3,#0x1
0x00036f58: strb r3,[r2,#0x4]
0x00036f5c: sub sp,r11,#0xc
0x00036f60: ldmia sp,{r11,sp,pc}
