# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00026778
# Existing name: Resource_GetName
# Instruction count: 10
0x00026778: mov r12,sp
0x0002677c: stmdb sp!,{r11,r12,lr,pc}
0x00026780: sub r11,r12,#0x4
0x00026784: sub sp,sp,#0x8
0x00026788: str r0,[r11,#-0x10]
0x0002678c: ldr r3,[r11,#-0x10]
0x00026790: add r3,r3,#0xa8
0x00026794: mov r0,r3
0x00026798: sub sp,r11,#0xc
0x0002679c: ldmia sp,{r11,sp,pc}
