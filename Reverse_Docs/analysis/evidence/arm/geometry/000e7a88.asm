# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e7a88
# Existing name: FixedShiftLeft
# Instruction count: 18
0x000e7a88: mov r12,sp
0x000e7a8c: stmdb sp!,{r11,r12,lr,pc}
0x000e7a90: sub r11,r12,#0x4
0x000e7a94: sub sp,sp,#0x10
0x000e7a98: str r0,[r11,#-0x10]
0x000e7a9c: str r1,[r11,#-0x14]
0x000e7aa0: sub r0,r11,#0x18
0x000e7aa4: ldr r3,[r11,#-0x10]
0x000e7aa8: ldr r2,[r3,#0x0]
0x000e7aac: ldr r3,[r11,#-0x14]
0x000e7ab0: mov r3,r2, lsl r3 ; MOV R3,R2,LSL R3: low eight count bits; LSL by 32..255 yields zero.
0x000e7ab4: mov r1,r3
0x000e7ab8: mov r2,#0x0
0x000e7abc: bl 0x00010d98
0x000e7ac0: ldr r3,[r11,#-0x18]
0x000e7ac4: mov r0,r3
0x000e7ac8: sub sp,r11,#0xc
0x000e7acc: ldmia sp,{r11,sp,pc}
