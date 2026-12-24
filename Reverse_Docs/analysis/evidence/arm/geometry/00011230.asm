# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00011230
# Existing name: FixedShiftRight
# Instruction count: 18
0x00011230: mov r12,sp
0x00011234: stmdb sp!,{r11,r12,lr,pc}
0x00011238: sub r11,r12,#0x4
0x0001123c: sub sp,sp,#0x10
0x00011240: str r0,[r11,#-0x10]
0x00011244: str r1,[r11,#-0x14]
0x00011248: sub r0,r11,#0x18
0x0001124c: ldr r3,[r11,#-0x10]
0x00011250: ldr r2,[r3,#0x0]
0x00011254: ldr r3,[r11,#-0x14]
0x00011258: mov r3,r2, asr r3 ; MOV R3,R2,ASR R3: low eight count bits; ASR by 32..255 yields 0 or -1 according to the input sign.
0x0001125c: mov r1,r3
0x00011260: mov r2,#0x0
0x00011264: bl 0x00010d98
0x00011268: ldr r3,[r11,#-0x18]
0x0001126c: mov r0,r3
0x00011270: sub sp,r11,#0xc
0x00011274: ldmia sp,{r11,sp,pc}
