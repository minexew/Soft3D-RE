# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000ece68
# Existing name: MsgReceiverInterface_SendMessage
# Instruction count: 26
0x000ece68: mov r12,sp
0x000ece6c: stmdb sp!,{r11,r12,lr,pc}
0x000ece70: sub r11,r12,#0x4
0x000ece74: sub sp,sp,#0x18
0x000ece78: str r0,[r11,#-0x10]
0x000ece7c: str r1,[r11,#-0x14]
0x000ece80: str r2,[r11,#-0x18]
0x000ece84: str r3,[r11,#-0x1c]
0x000ece88: ldr r3,[r11,#-0x10]
0x000ece8c: mov r2,#0x8
0x000ece90: ldr r3,[r3,#0x0]
0x000ece94: add r3,r2,r3
0x000ece98: ldr r3,[r3,#0x0]
0x000ece9c: ldr r0,[r11,#-0x10]
0x000ecea0: blx r3
0x000ecea4: str r0,[r11,#-0x20]
0x000ecea8: ldr r3,[r11,#-0x20]
0x000eceac: cmp r3,#0x0
0x000eceb0: beq 0x000ecec8
0x000eceb4: ldr r0,[r11,#-0x20]
0x000eceb8: ldr r1,[r11,#-0x14]
0x000ecebc: ldr r2,[r11,#-0x18]
0x000ecec0: ldr r3,[r11,#-0x1c]
0x000ecec4: bl 0x000ecc8c
0x000ecec8: sub sp,r11,#0xc
0x000ececc: ldmia sp,{r11,sp,pc}
