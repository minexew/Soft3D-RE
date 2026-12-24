# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e5a24
# Existing name: PointerVector_SizeDuplicate2
# Instruction count: 10
0x000e5a24: mov r12,sp
0x000e5a28: stmdb sp!,{r11,r12,lr,pc}
0x000e5a2c: sub r11,r12,#0x4
0x000e5a30: sub sp,sp,#0x8
0x000e5a34: str r0,[r11,#-0x10]
0x000e5a38: ldr r3,[r11,#-0x10]
0x000e5a3c: ldr r3,[r3,#0x0]
0x000e5a40: mov r0,r3
0x000e5a44: sub sp,r11,#0xc
0x000e5a48: ldmia sp,{r11,sp,pc}
