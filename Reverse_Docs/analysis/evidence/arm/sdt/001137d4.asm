# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001137d4
# Existing name: AudioManager_PlaySoundByIndex
# Instruction count: 19
0x001137d4: mov r12,sp
0x001137d8: stmdb sp!,{r11,r12,lr,pc}
0x001137dc: sub r11,r12,#0x4
0x001137e0: sub sp,sp,#0x10
0x001137e4: str r0,[r11,#-0x10]
0x001137e8: str r1,[r11,#-0x14]
0x001137ec: mov r3,r2
0x001137f0: strb r3,[r11,#-0x15]
0x001137f4: ldr r1,[r11,#-0x10]
0x001137f8: ldr r3,[r11,#-0x14]
0x001137fc: mov r2,r3, lsl #0x7
0x00113800: ldr r3,[r1,#0x0]
0x00113804: add r3,r2,r3
0x00113808: ldrb r2,[r11,#-0x15]
0x0011380c: ldr r0,[r11,#-0x10]
0x00113810: mov r1,r3
0x00113814: bl 0x00113950
0x00113818: sub sp,r11,#0xc
0x0011381c: ldmia sp,{r11,sp,pc}
