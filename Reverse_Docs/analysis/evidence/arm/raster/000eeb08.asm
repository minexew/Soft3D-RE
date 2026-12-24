# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000eeb08
# Existing name: Raster_GetDepth
# Instruction count: 30
0x000eeb08: mov r12,sp
0x000eeb0c: stmdb sp!,{r4,r11,r12,lr,pc}
0x000eeb10: sub r11,r12,#0x4
0x000eeb14: sub sp,sp,#0x14
0x000eeb18: str r0,[r11,#-0x18]
0x000eeb1c: str r1,[r11,#-0x1c]
0x000eeb20: str r2,[r11,#-0x20]
0x000eeb24: ldr r3,[r11,#-0x18]
0x000eeb28: ldr r2,[r3,#0x220]
0x000eeb2c: ldr r3,[r11,#-0x20]
0x000eeb30: mul r1,r3,r2
0x000eeb34: str r1,[r11,#-0x24]
0x000eeb38: ldr r3,[r11,#-0x1c]
0x000eeb3c: ldr r2,[r11,#-0x24]
0x000eeb40: add r2,r2,r3
0x000eeb44: str r2,[r11,#-0x24]
0x000eeb48: ldr r3,[r11,#-0x24]
0x000eeb4c: mov r4,r3, lsl #0x2
0x000eeb50: ldr r2,[r11,#-0x18]
0x000eeb54: mov r3,#0x1a40
0x000eeb58: add r3,r3,#0x28
0x000eeb5c: ldr r0,[r2,r3]
0x000eeb60: bl 0x00071a5c
0x000eeb64: add r4,r4,r0
0x000eeb68: str r4,[r11,#-0x24]
0x000eeb6c: ldr r1,[r11,#-0x24]
0x000eeb70: ldrh r3,[r1,#0x2]
0x000eeb74: mov r0,r3
0x000eeb78: sub sp,r11,#0x10
0x000eeb7c: ldmia sp,{r4,r11,sp,pc}
