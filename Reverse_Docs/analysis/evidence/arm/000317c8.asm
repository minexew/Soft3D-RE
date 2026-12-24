# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000317c8
# Existing name: GetFilePakFromManager
# Instruction count: 10
0x000317c8: mov r12,sp
0x000317cc: stmdb sp!,{r11,r12,lr,pc}
0x000317d0: sub r11,r12,#0x4
0x000317d4: sub sp,sp,#0x8
0x000317d8: str r0,[r11,#-0x10]
0x000317dc: ldr r3,[r11,#-0x10]
0x000317e0: add r3,r3,#0x28
0x000317e4: mov r0,r3
0x000317e8: sub sp,r11,#0xc
0x000317ec: ldmia sp,{r11,sp,pc}
