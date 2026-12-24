# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00071ae4
# Existing name: AudioManager_SetSoundNameTable
# Instruction count: 11
0x00071ae4: mov r12,sp
0x00071ae8: stmdb sp!,{r11,r12,lr,pc}
0x00071aec: sub r11,r12,#0x4
0x00071af0: sub sp,sp,#0x8
0x00071af4: str r0,[r11,#-0x10]
0x00071af8: str r1,[r11,#-0x14]
0x00071afc: ldr r2,[r11,#-0x10]
0x00071b00: ldr r3,[r11,#-0x14]
0x00071b04: str r3,[r2,#0x0]
0x00071b08: sub sp,r11,#0xc
0x00071b0c: ldmia sp,{r11,sp,pc}
