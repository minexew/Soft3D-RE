# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0001151c
# Existing name: FixedGreater
# Instruction count: 16
0x0001151c: mov r12,sp
0x00011520: stmdb sp!,{r11,r12,lr,pc}
0x00011524: sub r11,r12,#0x4
0x00011528: sub sp,sp,#0x8
0x0001152c: str r0,[r11,#-0x10]
0x00011530: str r1,[r11,#-0x14]
0x00011534: ldr r3,[r11,#-0x10]
0x00011538: ldr r2,[r11,#-0x14]
0x0001153c: ldr r1,[r3,#0x0]
0x00011540: ldr r3,[r2,#0x0]
0x00011544: cmp r1,r3
0x00011548: movle r3,#0x0
0x0001154c: movgt r3,#0x1
0x00011550: mov r0,r3
0x00011554: sub sp,r11,#0xc
0x00011558: ldmia sp,{r11,sp,pc}
