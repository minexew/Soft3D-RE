# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00026750
# Existing name: Resource_GetDirectory
# Instruction count: 10
0x00026750: mov r12,sp
0x00026754: stmdb sp!,{r11,r12,lr,pc}
0x00026758: sub r11,r12,#0x4
0x0002675c: sub sp,sp,#0x8
0x00026760: str r0,[r11,#-0x10]
0x00026764: ldr r3,[r11,#-0x10]
0x00026768: add r3,r3,#0xe8
0x0002676c: mov r0,r3
0x00026770: sub sp,r11,#0xc
0x00026774: ldmia sp,{r11,sp,pc}
