# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000f3794
# Existing name: Renderer_Present
# Instruction count: 12
0x000f3794: mov r12,sp
0x000f3798: stmdb sp!,{r11,r12,lr,pc}
0x000f379c: sub r11,r12,#0x4
0x000f37a0: sub sp,sp,#0x8
0x000f37a4: str r0,[r11,#-0x10]
0x000f37a8: ldr r2,[r11,#-0x10]
0x000f37ac: mov r3,#0x1a000
0x000f37b0: add r3,r3,#0x374
0x000f37b4: ldr r0,[r2,r3]
0x000f37b8: bl 0x000ca118
0x000f37bc: sub sp,r11,#0xc
0x000f37c0: ldmia sp,{r11,sp,pc}
