# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0000f850
# Existing name: OutputDataStream_DeletingDtor
# Instruction count: 21
0x0000f850: mov r12,sp
0x0000f854: stmdb sp!,{r11,r12,lr,pc}
0x0000f858: sub r11,r12,#0x4
0x0000f85c: sub sp,sp,#0x8
0x0000f860: str r0,[r11,#-0x10]
0x0000f864: ldr r2,[r11,#-0x10]
0x0000f868: ldr r3,[0xf8a4]
0x0000f86c: str r3,[r2,#0x0]
0x0000f870: ldr r0,[r11,#-0x10]
0x0000f874: bl 0x0000ee14
0x0000f878: mov r3,#0x1
0x0000f87c: and r3,r3,#0x3
0x0000f880: and r3,r3,#0xff
0x0000f884: cmp r3,#0x0
0x0000f888: beq 0x0000f894
0x0000f88c: ldr r0,[r11,#-0x10]
0x0000f890: bl 0x0013a18c
0x0000f894: ldr r3,[r11,#-0x10]
0x0000f898: mov r0,r3
0x0000f89c: sub sp,r11,#0xc
0x0000f8a0: ldmia sp,{r11,sp,pc}
