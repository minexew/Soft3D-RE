# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0009a270
# Existing name: Random_SetSeed
# Instruction count: 11
0x0009a270: mov r12,sp
0x0009a274: stmdb sp!,{r11,r12,lr,pc}
0x0009a278: sub r11,r12,#0x4
0x0009a27c: sub sp,sp,#0x8
0x0009a280: str r0,[r11,#-0x10]
0x0009a284: str r1,[r11,#-0x14]
0x0009a288: ldr r2,[r11,#-0x10]
0x0009a28c: ldr r3,[r11,#-0x14]
0x0009a290: str r3,[r2,#0x0]
0x0009a294: sub sp,r11,#0xc
0x0009a298: ldmia sp,{r11,sp,pc}
