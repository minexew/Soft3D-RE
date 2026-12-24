# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e2928
# Existing name: MotionBlurShader_ResetHistory
# Instruction count: 10
0x000e2928: mov r12,sp
0x000e292c: stmdb sp!,{r11,r12,lr,pc}
0x000e2930: sub r11,r12,#0x4
0x000e2934: sub sp,sp,#0x8
0x000e2938: str r0,[r11,#-0x10]
0x000e293c: ldr r2,[r11,#-0x10]
0x000e2940: mov r3,#0x1
0x000e2944: str r3,[r2,#0x18]
0x000e2948: sub sp,r11,#0xc
0x000e294c: ldmia sp,{r11,sp,pc}
