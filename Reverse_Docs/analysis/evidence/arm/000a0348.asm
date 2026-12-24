# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000a0348
# Existing name: S3dFilePak_GetEntryCount
# Instruction count: 10
0x000a0348: mov r12,sp
0x000a034c: stmdb sp!,{r11,r12,lr,pc}
0x000a0350: sub r11,r12,#0x4
0x000a0354: sub sp,sp,#0x8
0x000a0358: str r0,[r11,#-0x10]
0x000a035c: ldr r3,[r11,#-0x10]
0x000a0360: ldrsh r3,[r3,#0x1c]
0x000a0364: mov r0,r3
0x000a0368: sub sp,r11,#0xc
0x000a036c: ldmia sp,{r11,sp,pc}
