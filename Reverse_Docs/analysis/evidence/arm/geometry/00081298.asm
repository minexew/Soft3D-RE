# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00081298
# Existing name: PlaneDistanceToPoint
# Instruction count: 20
0x00081298: mov r12,sp
0x0008129c: stmdb sp!,{r11,r12,lr,pc}
0x000812a0: sub r11,r12,#0x4
0x000812a4: sub sp,sp,#0x10
0x000812a8: str r0,[r11,#-0x10]
0x000812ac: str r1,[r11,#-0x14]
0x000812b0: ldr r0,[r11,#-0x10]
0x000812b4: ldr r1,[r11,#-0x14]
0x000812b8: bl 0x00127e84
0x000812bc: str r0,[r11,#-0x1c]
0x000812c0: sub r0,r11,#0x1c
0x000812c4: ldr r3,[r11,#-0x10]
0x000812c8: add r3,r3,#0xc
0x000812cc: mov r1,r3
0x000812d0: bl 0x000111e4
0x000812d4: str r0,[r11,#-0x18]
0x000812d8: ldr r3,[r11,#-0x18]
0x000812dc: mov r0,r3
0x000812e0: sub sp,r11,#0xc
0x000812e4: ldmia sp,{r11,sp,pc}
