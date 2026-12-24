# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00030fdc
# Existing name: GrayShader_Ctor
# Instruction count: 16
0x00030fdc: mov r12,sp
0x00030fe0: stmdb sp!,{r11,r12,lr,pc}
0x00030fe4: sub r11,r12,#0x4
0x00030fe8: sub sp,sp,#0x8
0x00030fec: str r0,[r11,#-0x10]
0x00030ff0: str r1,[r11,#-0x14]
0x00030ff4: ldr r0,[r11,#-0x10]
0x00030ff8: ldr r1,[r11,#-0x14]
0x00030ffc: bl 0x000aeb30
0x00031000: ldr r2,[r11,#-0x10]
0x00031004: ldr r3,[0x3101c]
0x00031008: str r3,[r2,#0x0]
0x0003100c: ldr r3,[r11,#-0x10]
0x00031010: mov r0,r3
0x00031014: sub sp,r11,#0xc
0x00031018: ldmia sp,{r11,sp,pc}
