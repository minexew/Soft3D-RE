# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000b58ec
# Existing name: FixedToInt
# Instruction count: 11
0x000b58ec: mov r12,sp
0x000b58f0: stmdb sp!,{r11,r12,lr,pc}
0x000b58f4: sub r11,r12,#0x4
0x000b58f8: sub sp,sp,#0x8
0x000b58fc: str r0,[r11,#-0x10]
0x000b5900: ldr r3,[r11,#-0x10]
0x000b5904: ldr r3,[r3,#0x0]
0x000b5908: mov r3,r3, asr #0x10
0x000b590c: mov r0,r3
0x000b5910: sub sp,r11,#0xc
0x000b5914: ldmia sp,{r11,sp,pc}
