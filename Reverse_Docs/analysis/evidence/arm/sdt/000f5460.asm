# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000f5460
# Existing name: AudioManager_PlaySoundByIndex
# Instruction count: 20
0x000f5460: mov r12,sp
0x000f5464: stmdb sp!,{r11,r12,lr,pc}
0x000f5468: sub r11,r12,#0x4
0x000f546c: sub sp,sp,#0x10
0x000f5470: str r0,[r11,#-0x10]
0x000f5474: str r1,[r11,#-0x14]
0x000f5478: mov r3,r2
0x000f547c: strb r3,[r11,#-0x15]
0x000f5480: ldr r0,[r11,#-0x10]
0x000f5484: ldr r1,[r11,#-0x10]
0x000f5488: ldr r3,[r11,#-0x14]
0x000f548c: mov r2,r3, lsl #0x7
0x000f5490: ldr r3,[r1,#0x2c]
0x000f5494: add r3,r2,r3
0x000f5498: ldrb r2,[r11,#-0x15]
0x000f549c: ldr r0,[r0,#0x28]
0x000f54a0: mov r1,r3
0x000f54a4: bl 0x00113950
0x000f54a8: sub sp,r11,#0xc
0x000f54ac: ldmia sp,{r11,sp,pc}
