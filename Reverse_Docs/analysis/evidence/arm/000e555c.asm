# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e555c
# Existing name: Resource_GetPath
# Instruction count: 10
0x000e555c: mov r12,sp
0x000e5560: stmdb sp!,{r11,r12,lr,pc}
0x000e5564: sub r11,r12,#0x4
0x000e5568: sub sp,sp,#0x8
0x000e556c: str r0,[r11,#-0x10]
0x000e5570: ldr r3,[r11,#-0x10]
0x000e5574: add r3,r3,#0x28
0x000e5578: mov r0,r3
0x000e557c: sub sp,r11,#0xc
0x000e5580: ldmia sp,{r11,sp,pc}
