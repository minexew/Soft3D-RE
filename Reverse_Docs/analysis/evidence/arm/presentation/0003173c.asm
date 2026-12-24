# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x0003173c
# Existing name: FadeShader_SetRenderer
# Instruction count: 11
0x0003173c: mov r12,sp
0x00031740: stmdb sp!,{r11,r12,lr,pc}
0x00031744: sub r11,r12,#0x4
0x00031748: sub sp,sp,#0x8
0x0003174c: str r0,[r11,#-0x10]
0x00031750: str r1,[r11,#-0x14]
0x00031754: ldr r2,[r11,#-0x10]
0x00031758: ldr r3,[r11,#-0x14]
0x0003175c: str r3,[r2,#0x14]
0x00031760: sub sp,r11,#0xc
0x00031764: ldmia sp,{r11,sp,pc}
