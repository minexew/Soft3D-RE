# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00011654
# Existing name: FixedLessEqual
# Instruction count: 16
0x00011654: mov r12,sp
0x00011658: stmdb sp!,{r11,r12,lr,pc}
0x0001165c: sub r11,r12,#0x4
0x00011660: sub sp,sp,#0x8
0x00011664: str r0,[r11,#-0x10]
0x00011668: str r1,[r11,#-0x14]
0x0001166c: ldr r3,[r11,#-0x10]
0x00011670: ldr r2,[r11,#-0x14]
0x00011674: ldr r1,[r3,#0x0]
0x00011678: ldr r3,[r2,#0x0]
0x0001167c: cmp r1,r3
0x00011680: movgt r3,#0x0
0x00011684: movle r3,#0x1
0x00011688: mov r0,r3
0x0001168c: sub sp,r11,#0xc
0x00011690: ldmia sp,{r11,sp,pc}
