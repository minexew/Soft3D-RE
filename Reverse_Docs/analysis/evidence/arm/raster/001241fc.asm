# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001241fc
# Existing name: Fixed_GetReciprocalTable
# Instruction count: 5
0x001241fc: mov r12,sp
0x00124200: stmdb sp!,{r11,r12,lr,pc}
0x00124204: sub r11,r12,#0x4
0x00124208: ldr r0,[0x124210]
0x0012420c: ldmia sp,{r11,sp,pc}
