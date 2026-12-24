# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e5c5c
# Existing name: ResourceCache_DeleteNode
# Instruction count: 20
0x000e5c5c: mov r12,sp
0x000e5c60: stmdb sp!,{r11,r12,lr,pc}
0x000e5c64: sub r11,r12,#0x4
0x000e5c68: sub sp,sp,#0x10
0x000e5c6c: str r0,[r11,#-0x10]
0x000e5c70: str r1,[r11,#-0x14]
0x000e5c74: ldr r3,[r11,#-0x14]
0x000e5c78: ldr r3,[r3,#0x104]
0x000e5c7c: str r3,[r11,#-0x18]
0x000e5c80: ldr r3,[r11,#-0x14]
0x000e5c84: cmp r3,#0x0
0x000e5c88: beq 0x000e5c9c
0x000e5c8c: ldr r0,[r11,#-0x14]
0x000e5c90: bl 0x0013a18c
0x000e5c94: mov r3,#0x0
0x000e5c98: str r3,[r11,#-0x14]
0x000e5c9c: ldr r3,[r11,#-0x18]
0x000e5ca0: mov r0,r3
0x000e5ca4: sub sp,r11,#0xc
0x000e5ca8: ldmia sp,{r11,sp,pc}
