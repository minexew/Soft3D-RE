# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0000f500
# Existing name: TextureRes_LoadStx
# Instruction count: 14
0x0000f500: mov r12,sp
0x0000f504: stmdb sp!,{r11,r12,lr,pc}
0x0000f508: sub r11,r12,#0x4
0x0000f50c: sub sp,sp,#0x10
0x0000f510: str r0,[r11,#-0x10]
0x0000f514: str r1,[r11,#-0x14]
0x0000f518: str r2,[r11,#-0x18]
0x0000f51c: ldr r3,[r11,#-0x10]
0x0000f520: add r0,r3,#0x12c
0x0000f524: ldr r1,[r11,#-0x14]
0x0000f528: ldr r2,[r11,#-0x18]
0x0000f52c: bl 0x000d84a0
0x0000f530: sub sp,r11,#0xc
0x0000f534: ldmia sp,{r11,sp,pc}
