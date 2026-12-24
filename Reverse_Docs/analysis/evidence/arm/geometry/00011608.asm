# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00011608
# Existing name: FixedSubtract
# Instruction count: 19
0x00011608: mov r12,sp
0x0001160c: stmdb sp!,{r11,r12,lr,pc}
0x00011610: sub r11,r12,#0x4
0x00011614: sub sp,sp,#0x10
0x00011618: str r0,[r11,#-0x10]
0x0001161c: str r1,[r11,#-0x14]
0x00011620: sub r0,r11,#0x18
0x00011624: ldr r3,[r11,#-0x10]
0x00011628: ldr r2,[r11,#-0x14]
0x0001162c: ldr r1,[r3,#0x0]
0x00011630: ldr r3,[r2,#0x0]
0x00011634: rsb r3,r3,r1
0x00011638: mov r1,r3
0x0001163c: mov r2,#0x0
0x00011640: bl 0x00010d98
0x00011644: ldr r3,[r11,#-0x18]
0x00011648: mov r0,r3
0x0001164c: sub sp,r11,#0xc
0x00011650: ldmia sp,{r11,sp,pc}
