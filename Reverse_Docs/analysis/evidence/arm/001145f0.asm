# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x001145f0
# Existing name: GetAudioDataPcmBuffer
# Instruction count: 10
0x001145f0: mov r12,sp
0x001145f4: stmdb sp!,{r11,r12,lr,pc}
0x001145f8: sub r11,r12,#0x4
0x001145fc: sub sp,sp,#0x8
0x00114600: str r0,[r11,#-0x10]
0x00114604: ldr r3,[r11,#-0x10]
0x00114608: ldr r3,[r3,#0x130]
0x0011460c: mov r0,r3
0x00114610: sub sp,r11,#0xc
0x00114614: ldmia sp,{r11,sp,pc}
