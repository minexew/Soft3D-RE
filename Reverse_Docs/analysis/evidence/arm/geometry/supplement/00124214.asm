# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00124214
# Existing name: Fixed_ReadReciprocalTable
# Instruction count: 11
0x00124214: mov r12,sp
0x00124218: stmdb sp!,{r11,r12,lr,pc}
0x0012421c: sub r11,r12,#0x4
0x00124220: sub sp,sp,#0x8
0x00124224: strh r0,[r11,#-0xe]
0x00124228: ldr r2,[0x124240]
0x0012422c: ldrh r3,[r11,#-0xe]
0x00124230: ldr r3,[r2,r3,lsl #0x2]
0x00124234: mov r0,r3
0x00124238: sub sp,r11,#0xc
0x0012423c: ldmia sp,{r11,sp,pc}
