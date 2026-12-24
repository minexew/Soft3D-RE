# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0003e900
# Existing name: StateMachine_Player_Exit
# Instruction count: 15
0x0003e900: mov r12,sp
0x0003e904: stmdb sp!,{r11,r12,lr,pc}
0x0003e908: sub r11,r12,#0x4
0x0003e90c: sub sp,sp,#0x8
0x0003e910: str r0,[r11,#-0x10]
0x0003e914: ldr r3,[r11,#-0x10]
0x0003e918: ldr r3,[r3,#0x4]
0x0003e91c: cmp r3,#0x0
0x0003e920: beq 0x0003e934
0x0003e924: ldr r3,[r11,#-0x10]
0x0003e928: ldr r0,[r11,#-0x10]
0x0003e92c: ldr r1,[r3,#0x4]
0x0003e930: bl 0x0003ea30
0x0003e934: sub sp,r11,#0xc
0x0003e938: ldmia sp,{r11,sp,pc}
