# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00077a18
# Existing name: Creature_IsWithinRadius
# Instruction count: 27
0x00077a18: mov r12,sp
0x00077a1c: stmdb sp!,{r11,r12,lr,pc}
0x00077a20: sub r11,r12,#0x4
0x00077a24: sub sp,sp,#0x10
0x00077a28: str r0,[r11,#-0x10]
0x00077a2c: str r1,[r11,#-0x14]
0x00077a30: ldr r3,[r11,#-0x10]
0x00077a34: add r3,r3,#0xc
0x00077a38: ldr r0,[r11,#-0x14]
0x00077a3c: mov r1,r3
0x00077a40: bl 0x00129824
0x00077a44: str r0,[r11,#-0x18]
0x00077a48: sub r0,r11,#0x18
0x00077a4c: ldr r3,[r11,#-0x14] ; Second comparison pointer is center+0x0c, not the third function argument.
0x00077a50: add r3,r3,#0xc
0x00077a54: mov r1,r3
0x00077a58: bl 0x00011654
0x00077a5c: cmp r0,#0x0
0x00077a60: beq 0x00077a70
0x00077a64: mov r3,#0x1
0x00077a68: str r3,[r11,#-0x1c]
0x00077a6c: b 0x00077a78
0x00077a70: mov r3,#0x0
0x00077a74: str r3,[r11,#-0x1c]
0x00077a78: ldr r0,[r11,#-0x1c]
0x00077a7c: sub sp,r11,#0xc
0x00077a80: ldmia sp,{r11,sp,pc}
