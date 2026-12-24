# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0011773c
# Existing name: Stream_GetSize
# Instruction count: 11
0x0011773c: mov r12,sp
0x00117740: stmdb sp!,{r11,r12,lr,pc}
0x00117744: sub r11,r12,#0x4
0x00117748: sub sp,sp,#0x8
0x0011774c: str r0,[r11,#-0x10]
0x00117750: ldr r3,[r11,#-0x10]
0x00117754: ldr r3,[r3,#0x8]
0x00117758: sub r3,r3,#0x1
0x0011775c: mov r0,r3
0x00117760: sub sp,r11,#0xc
0x00117764: ldmia sp,{r11,sp,pc}
