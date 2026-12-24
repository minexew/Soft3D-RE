# Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
# Tool: disassemble_function; corrected native offset: 0x00128944
# Existing name: FixedVec3_TransformMatrix
# Instruction count: 54
0x00128944: mov r12,sp
0x00128948: stmdb sp!,{r4,r5,r6,r7,r8,r9,r10,r11,r12,lr,pc}
0x0012894c: sub r11,r12,#0x4
0x00128950: sub sp,sp,#0x1c
0x00128954: str r0,[r11,#-0x30]
0x00128958: str r1,[r11,#-0x34]
0x0012895c: str r2,[r11,#-0x38]
0x00128960: ldr r3,[r11,#-0x30]
0x00128964: str r3,[r11,#-0x3c]
0x00128968: ldr r3,[r11,#-0x34]
0x0012896c: str r3,[r11,#-0x40]
0x00128970: ldr r3,[r11,#-0x38]
0x00128974: str r3,[r11,#-0x44]
0x00128978: ldr r0,[r11,#-0x3c]
0x0012897c: ldr r1,[r11,#-0x40]
0x00128980: ldr r2,[r11,#-0x44]
0x00128984: ldmia r1!,{r3,r4,r5}
0x00128988: ldr r6,[r2,#0x0]
0x0012898c: ldr r7,[r2,#0x10]
0x00128990: ldr r8,[r2,#0x20]
0x00128994: ldr r9,[r2,#0x30]
0x00128998: smull r10,r12,r6,r3
0x0012899c: smlal r10,r12,r7,r4
0x001289a0: smlal r10,r12,r8,r5
0x001289a4: mov r10,r10, lsr #0x10
0x001289a8: orr r10,r10,r12, lsl #0x10
0x001289ac: add r10,r10,r9
0x001289b0: str r10,[r0,#0x0]
0x001289b4: ldr r6,[r2,#0x4]
0x001289b8: ldr r7,[r2,#0x14]
0x001289bc: ldr r8,[r2,#0x24]
0x001289c0: ldr r9,[r2,#0x34]
0x001289c4: smull r10,r12,r6,r3
0x001289c8: smlal r10,r12,r7,r4
0x001289cc: smlal r10,r12,r8,r5
0x001289d0: mov r10,r10, lsr #0x10
0x001289d4: orr r10,r10,r12, lsl #0x10
0x001289d8: add r10,r10,r9
0x001289dc: str r10,[r0,#0x4]
0x001289e0: ldr r6,[r2,#0x8]
0x001289e4: ldr r7,[r2,#0x18]
0x001289e8: ldr r8,[r2,#0x28]
0x001289ec: ldr r9,[r2,#0x38]
0x001289f0: smull r10,r12,r6,r3
0x001289f4: smlal r10,r12,r7,r4
0x001289f8: smlal r10,r12,r8,r5
0x001289fc: mov r10,r10, lsr #0x10
0x00128a00: orr r10,r10,r12, lsl #0x10
0x00128a04: add r10,r10,r9
0x00128a08: str r10,[r0,#0x8]
0x00128a0c: ldr r3,[r11,#-0x30]
0x00128a10: mov r0,r3
0x00128a14: sub sp,r11,#0x28
0x00128a18: ldmia sp,{r4,r5,r6,r7,r8,r9,r10,r11,sp,pc}
