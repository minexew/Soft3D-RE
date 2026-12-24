# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x000e4990
# Existing name: TwistShader_ExpandRgb565
# Instruction count: 18
0x000e4990: mov r12,sp
0x000e4994: stmdb sp!,{r4,r5,r11,r12,lr,pc}
0x000e4998: sub r11,r12,#0x4
0x000e499c: sub sp,sp,#0x8
0x000e49a0: str r0,[r11,#-0x18]
0x000e49a4: mov r3,r1
0x000e49a8: strh r3,[r11,#-0x1a]
0x000e49ac: ldrh r0,[r11,#-0x1a]
0x000e49b0: ldr r1,[r11,#-0x18]
0x000e49b4: and r3,r0,#0xf800
0x000e49b8: mov r3,r3, lsl #0x8
0x000e49bc: and r4,r0,#0x7e0
0x000e49c0: orr r3,r3,r4, lsl #0x5
0x000e49c4: and r4,r0,#0x1f
0x000e49c8: orr r5,r3,r4, lsl #0x3
0x000e49cc: str r5,[r1,#0x0]
0x000e49d0: sub sp,r11,#0x14
0x000e49d4: ldmia sp,{r4,r5,r11,sp,pc}
