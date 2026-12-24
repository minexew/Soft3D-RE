# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e3e8c
# Existing name: InkShader_IsActive
# Instruction count: 13
0x000e3e8c: mov r12,sp
0x000e3e90: stmdb sp!,{r11,r12,lr,pc}
0x000e3e94: sub r11,r12,#0x4
0x000e3e98: sub sp,sp,#0x8
0x000e3e9c: str r0,[r11,#-0x10]
0x000e3ea0: ldr r3,[r11,#-0x10]
0x000e3ea4: ldr r3,[r3,#0x1c]
0x000e3ea8: cmp r3,#0x0
0x000e3eac: moveq r3,#0x0
0x000e3eb0: movne r3,#0x1
0x000e3eb4: mov r0,r3
0x000e3eb8: sub sp,r11,#0xc
0x000e3ebc: ldmia sp,{r11,sp,pc}
