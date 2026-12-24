# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000b5918
# Existing name: Raster_SetTextureEnabled
# Instruction count: 14
0x000b5918: mov r12,sp
0x000b591c: stmdb sp!,{r11,r12,lr,pc}
0x000b5920: sub r11,r12,#0x4
0x000b5924: sub sp,sp,#0x8
0x000b5928: str r0,[r11,#-0x10]
0x000b592c: mov r3,r1
0x000b5930: strb r3,[r11,#-0x11]
0x000b5934: ldr r1,[r11,#-0x10]
0x000b5938: mov r3,#0x1e40
0x000b593c: add r3,r3,#0xd
0x000b5940: ldrb r2,[r11,#-0x11]
0x000b5944: strb r2,[r1,r3]
0x000b5948: sub sp,r11,#0xc
0x000b594c: ldmia sp,{r11,sp,pc}
