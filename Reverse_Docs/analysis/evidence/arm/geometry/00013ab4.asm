# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00013ab4
# Existing name: FixedGreaterEqual
# Instruction count: 16
0x00013ab4: mov r12,sp
0x00013ab8: stmdb sp!,{r11,r12,lr,pc}
0x00013abc: sub r11,r12,#0x4
0x00013ac0: sub sp,sp,#0x8
0x00013ac4: str r0,[r11,#-0x10]
0x00013ac8: str r1,[r11,#-0x14]
0x00013acc: ldr r3,[r11,#-0x10]
0x00013ad0: ldr r2,[r11,#-0x14]
0x00013ad4: ldr r1,[r3,#0x0]
0x00013ad8: ldr r3,[r2,#0x0]
0x00013adc: cmp r1,r3
0x00013ae0: movlt r3,#0x0
0x00013ae4: movge r3,#0x1
0x00013ae8: mov r0,r3
0x00013aec: sub sp,r11,#0xc
0x00013af0: ldmia sp,{r11,sp,pc}
