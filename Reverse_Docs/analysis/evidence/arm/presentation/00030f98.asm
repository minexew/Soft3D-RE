# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00030f98
# Existing name: BlindShader_Ctor
# Instruction count: 16
0x00030f98: mov r12,sp
0x00030f9c: stmdb sp!,{r11,r12,lr,pc}
0x00030fa0: sub r11,r12,#0x4
0x00030fa4: sub sp,sp,#0x8
0x00030fa8: str r0,[r11,#-0x10]
0x00030fac: str r1,[r11,#-0x14]
0x00030fb0: ldr r0,[r11,#-0x10]
0x00030fb4: ldr r1,[r11,#-0x14]
0x00030fb8: bl 0x000aeb30
0x00030fbc: ldr r2,[r11,#-0x10]
0x00030fc0: ldr r3,[0x30fd8]
0x00030fc4: str r3,[r2,#0x0]
0x00030fc8: ldr r3,[r11,#-0x10]
0x00030fcc: mov r0,r3
0x00030fd0: sub sp,r11,#0xc
0x00030fd4: ldmia sp,{r11,sp,pc}
