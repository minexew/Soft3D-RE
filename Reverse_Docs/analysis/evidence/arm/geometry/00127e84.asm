# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00127e84
# Existing name: FixedVec3_Dot
# Instruction count: 15
0x00127e84: mov r12,sp
0x00127e88: stmdb sp!,{r4,r5,r6,r7,r8,r9,r11,r12,lr,pc}
0x00127e8c: sub r11,r12,#0x4
0x00127e90: sub sp,sp,#0x8
0x00127e94: str r0,[r11,#-0x28]
0x00127e98: str r1,[r11,#-0x2c]
0x00127e9c: ldmia r0!,{r2,r3,r4}
0x00127ea0: ldmia r1!,{r5,r6,r7}
0x00127ea4: smull r8,r9,r2,r5
0x00127ea8: smlal r8,r9,r3,r6
0x00127eac: smlal r8,r9,r4,r7
0x00127eb0: mov r8,r8, lsr #0x10
0x00127eb4: orr r0,r8,r9, lsl #0x10
0x00127eb8: sub sp,r11,#0x24
0x00127ebc: ldmia sp,{r4,r5,r6,r7,r8,r9,r11,sp,pc}
