# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000111e4
# Existing name: FixedAdd
# Instruction count: 19
0x000111e4: mov r12,sp
0x000111e8: stmdb sp!,{r11,r12,lr,pc}
0x000111ec: sub r11,r12,#0x4
0x000111f0: sub sp,sp,#0x10
0x000111f4: str r0,[r11,#-0x10]
0x000111f8: str r1,[r11,#-0x14]
0x000111fc: sub r0,r11,#0x18
0x00011200: ldr r3,[r11,#-0x10]
0x00011204: ldr r2,[r11,#-0x14]
0x00011208: ldr r1,[r3,#0x0]
0x0001120c: ldr r3,[r2,#0x0]
0x00011210: add r3,r1,r3
0x00011214: mov r1,r3
0x00011218: mov r2,#0x0
0x0001121c: bl 0x00010d98
0x00011220: ldr r3,[r11,#-0x18]
0x00011224: mov r0,r3
0x00011228: sub sp,r11,#0xc
0x0001122c: ldmia sp,{r11,sp,pc}
