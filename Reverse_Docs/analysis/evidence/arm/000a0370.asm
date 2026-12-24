# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000a0370
# Existing name: S3dFilePak_SetEngine
# Instruction count: 19
0x000a0370: mov r12,sp
0x000a0374: stmdb sp!,{r11,r12,lr,pc}
0x000a0378: sub r11,r12,#0x4
0x000a037c: sub sp,sp,#0x8
0x000a0380: str r0,[r11,#-0x10]
0x000a0384: str r1,[r11,#-0x14]
0x000a0388: ldr r3,[r11,#-0x10]
0x000a038c: add r0,r3,#0x8
0x000a0390: ldr r1,[r11,#-0x14]
0x000a0394: bl 0x0000f350
0x000a0398: ldr r0,[r11,#-0x10]
0x000a039c: ldr r1,[r11,#-0x14]
0x000a03a0: bl 0x0000f350
0x000a03a4: ldr r3,[r11,#-0x10]
0x000a03a8: add r0,r3,#0x34
0x000a03ac: ldr r1,[r11,#-0x14]
0x000a03b0: bl 0x0009b3ac
0x000a03b4: sub sp,r11,#0xc
0x000a03b8: ldmia sp,{r11,sp,pc}
