; program=/7days_a320.bin (7days_a320.bin)
; address=0x80a003e8; function=A320_GameMain; body=0x80a003e8..0x80a00507
; language=MIPS:LE:32:default; endian=little; loaded_decoder=mips32le.sla
; source=Raw_Binaries/7days_a320.bin; sha256=040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234
; tool=disassemble_function(program=/7days_a320.bin,address=0x80a003e8)
; A leading underscore is Ghidra's delay-slot marker in this listing.
80a003e8  addiu sp,sp,-0x30
80a003ec  sw ra,0x28(sp)
80a003f0  sw s1,0x24(sp)
80a003f4  sw s0,0x20(sp)
80a003f8  move s0,a0
80a003fc  li s1,0x1
80a00400  jal 0x80a048f8
80a00404  _addiu a0,sp,0x10
80a00408  addiu a0,sp,0x10
80a0040c  li a1,0x140
80a00410  jal 0x80a04990
80a00414  _li a2,0xf0
80a00418  lui a0,0x80b4
80a0041c  addiu a0,a0,0x3f30
80a00420  jal 0x80a0551c
80a00424  _move a1,s0
80a00428  lui a0,0x80b4
80a0042c  addiu a0,a0,0x3d30
80a00430  lui a1,0x80b4
80a00434  jal 0x80a0733c
80a00438  _addiu a1,a1,0x3f30
80a0043c  jal 0x80ad8970
80a00440  _ori a0,zero,0x9db4
80a00444  move s0,v0
80a00448  move a0,v0
80a0044c  clear a1
80a00450  addiu a2,sp,0x10
80a00454  jal 0x80a9ecb0
80a00458  _clear a3
80a0045c  lw v0,0x0(s0)
80a00460  lw v0,0xc(v0)
80a00464  jalr v0
80a00468  _move a0,s0
80a0046c  jal 0x80a66030
80a00470  _move a0,s0
80a00474  lui at,0x80b3
80a00478  sb s1,0x52e0(at)
80a0047c  lui at,0x80b4
80a00480  sw zero,-0x62ec(at)
80a00484  andi v0,s1,0xff
80a00488  beq v0,zero,0x80a004c8
80a0048c  _nop
80a00490  jal 0x80a0007c
80a00494  _clear a0
80a00498  bgez v0,0x80a004a8
80a0049c  _nop
80a004a0  j 0x80a004c8
80a004a4  _move s1,v0
80a004a8  jal 0x80a000fc
80a004ac  _move a0,s0
80a004b0  jal 0x80a661c8
80a004b4  _move a0,s0
80a004b8  lui v0,0x80b3
80a004bc  lbu v0,0x52e0(v0)
80a004c0  bne v0,zero,0x80a00490
80a004c4  _nop
80a004c8  lw v0,0x0(s0)
80a004cc  lw v0,0x1c(v0)
80a004d0  jalr v0
80a004d4  _move a0,s0
80a004d8  beq s0,zero,0x80a004f4
80a004dc  _move v0,s1
80a004e0  lw v0,0x0(s0)
80a004e4  lw v0,0x4(v0)
80a004e8  jalr v0
80a004ec  _move a0,s0
80a004f0  move v0,s1
80a004f4  lw ra,0x28(sp)
80a004f8  lw s1,0x24(sp)
80a004fc  lw s0,0x20(sp)
80a00500  jr ra
80a00504  _addiu sp,sp,0x30
