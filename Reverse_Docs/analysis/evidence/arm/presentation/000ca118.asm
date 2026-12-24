# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000ca118
# Existing name: Raster_Present
# Instruction count: 31
0x000ca118: mov r12,sp
0x000ca11c: stmdb sp!,{r4,r11,r12,lr,pc}
0x000ca120: sub r11,r12,#0x4
0x000ca124: sub sp,sp,#0xc
0x000ca128: str r0,[r11,#-0x18]
0x000ca12c: ldr r2,[r11,#-0x18]
0x000ca130: mov r3,#0x1a40
0x000ca134: add r3,r3,#0x28
0x000ca138: ldr r0,[r2,r3]
0x000ca13c: bl 0x00071a5c
0x000ca140: mov r4,r0
0x000ca144: ldr r2,[r11,#-0x18]
0x000ca148: mov r3,#0x1a40
0x000ca14c: add r3,r3,#0x3c
0x000ca150: ldr r3,[r2,r3]
0x000ca154: mov r2,#0x8
0x000ca158: ldr r3,[r3,#0x0]
0x000ca15c: add r1,r2,r3
0x000ca160: ldr r0,[r11,#-0x18]
0x000ca164: mov r2,#0x1a40
0x000ca168: add r2,r2,#0x3c
0x000ca16c: ldr lr,[r11,#-0x18]
0x000ca170: mov r3,#0x1a40
0x000ca174: add r3,r3,#0x20
0x000ca178: ldr r12,[r1,#0x0]
0x000ca17c: ldr r0,[r0,r2]
0x000ca180: mov r1,r4
0x000ca184: ldr r2,[lr,r3]
0x000ca188: blx r12
0x000ca18c: sub sp,r11,#0x10
0x000ca190: ldmia sp,{r4,r11,sp,pc}
