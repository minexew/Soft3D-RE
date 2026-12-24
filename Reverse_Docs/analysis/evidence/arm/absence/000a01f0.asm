# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000a01f0
# Existing name: S3dFilePak_Tell
# Instruction count: 21
0x000a01f0: mov r12,sp
0x000a01f4: stmdb sp!,{r11,r12,lr,pc}
0x000a01f8: sub r11,r12,#0x4
0x000a01fc: sub sp,sp,#0x8
0x000a0200: str r0,[r11,#-0x10]
0x000a0204: ldr r3,[r11,#-0x10]
0x000a0208: ldrsh r3,[r3,#0x1e]
0x000a020c: cmn r3,#0x1
0x000a0210: bne 0x000a0220
0x000a0214: mvn r3,#0x0
0x000a0218: str r3,[r11,#-0x14]
0x000a021c: b 0x000a0238
0x000a0220: ldr r3,[r11,#-0x10]
0x000a0224: ldr r2,[r11,#-0x10]
0x000a0228: ldr r1,[r3,#0x2c]
0x000a022c: ldr r3,[r2,#0x24]
0x000a0230: rsb r3,r3,r1
0x000a0234: str r3,[r11,#-0x14]
0x000a0238: ldr r0,[r11,#-0x14]
0x000a023c: sub sp,r11,#0xc
0x000a0240: ldmia sp,{r11,sp,pc}
