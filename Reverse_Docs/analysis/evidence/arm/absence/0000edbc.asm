# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0000edbc
# Existing name: OutputDataStream_Dtor
# Instruction count: 21
0x0000edbc: mov r12,sp
0x0000edc0: stmdb sp!,{r11,r12,lr,pc}
0x0000edc4: sub r11,r12,#0x4
0x0000edc8: sub sp,sp,#0x8
0x0000edcc: str r0,[r11,#-0x10]
0x0000edd0: ldr r2,[r11,#-0x10]
0x0000edd4: ldr r3,[0xee10]
0x0000edd8: str r3,[r2,#0x0]
0x0000eddc: ldr r0,[r11,#-0x10]
0x0000ede0: bl 0x0000ee14
0x0000ede4: mov r3,#0x1
0x0000ede8: and r3,r3,#0x2
0x0000edec: and r3,r3,#0xff
0x0000edf0: cmp r3,#0x0
0x0000edf4: beq 0x0000ee00
0x0000edf8: ldr r0,[r11,#-0x10]
0x0000edfc: bl 0x0013a18c
0x0000ee00: ldr r3,[r11,#-0x10]
0x0000ee04: mov r0,r3
0x0000ee08: sub sp,r11,#0xc
0x0000ee0c: ldmia sp,{r11,sp,pc}
