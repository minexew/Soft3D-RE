# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00011158
# Existing name: FixedMultiply
# Instruction count: 22
0x00011158: mov r12,sp
0x0001115c: stmdb sp!,{r6,r7,r11,r12,lr,pc}
0x00011160: sub r11,r12,#0x4
0x00011164: sub sp,sp,#0x10
0x00011168: str r0,[r11,#-0x18]
0x0001116c: str r1,[r11,#-0x1c]
0x00011170: ldr r3,[r11,#-0x18]
0x00011174: ldr r2,[r3,#0x0]
0x00011178: ldr r3,[r11,#-0x1c]
0x0001117c: ldr r3,[r3,#0x0]
0x00011180: smull r6,r7,r2,r3
0x00011184: mov r6,r6, lsr #0x10
0x00011188: orr r6,r6,r7, lsl #0x10
0x0001118c: str r6,[r11,#-0x20]
0x00011190: sub r0,r11,#0x24
0x00011194: ldr r1,[r11,#-0x20]
0x00011198: mov r2,#0x0
0x0001119c: bl 0x00010d98
0x000111a0: ldr r3,[r11,#-0x24]
0x000111a4: mov r0,r3
0x000111a8: sub sp,r11,#0x14
0x000111ac: ldmia sp,{r6,r7,r11,sp,pc}
