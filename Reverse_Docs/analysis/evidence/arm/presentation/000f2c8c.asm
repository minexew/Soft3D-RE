# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000f2c8c
# Existing name: StartGameEngineTimer
# Instruction count: 20
0x000f2c8c: mov r12,sp
0x000f2c90: stmdb sp!,{r4,r11,r12,lr,pc}
0x000f2c94: sub r11,r12,#0x4
0x000f2c98: sub sp,sp,#0xc
0x000f2c9c: str r0,[r11,#-0x18]
0x000f2ca0: str r1,[r11,#-0x1c]
0x000f2ca4: ldr r0,[0xf2cdc]
0x000f2ca8: ldr r1,[r11,#-0x1c]
0x000f2cac: bl 0x0000f298
0x000f2cb0: ldr r2,[r11,#-0x18]
0x000f2cb4: ldr r3,[r11,#-0x1c]
0x000f2cb8: str r3,[r2,#0x14]
0x000f2cbc: ldr r4,[r11,#-0x18]
0x000f2cc0: mov r0,#0xf4000
0x000f2cc4: add r0,r0,#0x240
0x000f2cc8: ldr r1,[r11,#-0x1c]
0x000f2ccc: bl 0x0013a19c
0x000f2cd0: str r0,[r4,#0x1c]
0x000f2cd4: sub sp,r11,#0x10
0x000f2cd8: ldmia sp,{r4,r11,sp,pc}
