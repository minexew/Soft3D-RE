# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000afce8
# Existing name: Fixed_ReciprocalQuarter
# Instruction count: 20
0x000afce8: mov r12,sp
0x000afcec: stmdb sp!,{r11,r12,lr,pc}
0x000afcf0: sub r11,r12,#0x4
0x000afcf4: sub sp,sp,#0x10
0x000afcf8: str r0,[r11,#-0x10]
0x000afcfc: ldr r3,[r11,#-0x10]
0x000afd00: ldr r3,[r3,#0x0]
0x000afd04: mov r3,r3, asr #0x2
0x000afd08: mov r0,#0x40000000
0x000afd0c: mov r1,r3
0x000afd10: bl 0x00139ffc
0x000afd14: str r0,[r11,#-0x14]
0x000afd18: sub r0,r11,#0x18
0x000afd1c: ldr r1,[r11,#-0x14]
0x000afd20: mov r2,#0x0
0x000afd24: bl 0x00010d98
0x000afd28: ldr r3,[r11,#-0x18]
0x000afd2c: mov r0,r3
0x000afd30: sub sp,r11,#0xc
0x000afd34: ldmia sp,{r11,sp,pc}
