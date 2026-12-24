# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000f30e8
# Existing name: Engine_UpdateFrame
# Instruction count: 20
0x000f30e8: mov r12,sp
0x000f30ec: stmdb sp!,{r11,r12,lr,pc}
0x000f30f0: sub r11,r12,#0x4
0x000f30f4: sub sp,sp,#0x8
0x000f30f8: str r0,[r11,#-0x10]
0x000f30fc: ldr r3,[r11,#-0x10]
0x000f3100: ldr r0,[r3,#0x80]
0x000f3104: bl 0x00031874
0x000f3108: ldr r3,[r11,#-0x10]
0x000f310c: ldr r0,[r3,#0x94]
0x000f3110: bl 0x000f3778
0x000f3114: ldr r3,[r11,#-0x10]
0x000f3118: mov r2,#0x2c
0x000f311c: ldr r3,[r3,#0x0]
0x000f3120: add r3,r2,r3
0x000f3124: ldr r3,[r3,#0x0]
0x000f3128: ldr r0,[r11,#-0x10]
0x000f312c: blx r3
0x000f3130: sub sp,r11,#0xc
0x000f3134: ldmia sp,{r11,sp,pc}
