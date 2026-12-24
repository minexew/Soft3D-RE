; program=/7days_a320.bin (7days_a320.bin)
; address=0x80ad6a20; function=A320_RuntimeEntry; body=0x80ad6a20..0x80ad6ad3
; language=MIPS:LE:32:default; endian=little; loaded_decoder=mips32le.sla
; source=Raw_Binaries/7days_a320.bin; sha256=040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234
; tool=disassemble_function(program=/7days_a320.bin,address=0x80ad6a20)
; A leading underscore is Ghidra's delay-slot marker in this listing.
80ad6a20  addiu sp,sp,-0x18
80ad6a24  bne a1,zero,0x80ad6aa8
80ad6a28  _sw ra,0x10(sp)
80ad6a2c  lui a0,0x80b4
80ad6a30  addiu a0,a0,-0x6320
80ad6a34  lui v0,0x80b4
80ad6a38  addiu v0,v0,0x4270
80ad6a3c  beq a0,v0,0x80ad6a54
80ad6a40  _nop
80ad6a44  sw zero,0x0(a0)
80ad6a48  addiu a0,a0,0x4
80ad6a4c  bne a0,v0,0x80ad6a44
80ad6a50  _nop
80ad6a54  lui a0,0x2
80ad6a58  jal 0x80ad6808
80ad6a5c  _ori a0,a0,0x5800
80ad6a60  lui at,0x80b4
80ad6a64  sw v0,-0x6320(at)
80ad6a68  beq v0,zero,0x80ad6a98
80ad6a6c  _li v1,-0x1
80ad6a70  lui a1,0x2
80ad6a74  move a0,v0
80ad6a78  clear v1
80ad6a7c  ori a1,a1,0x57ff
80ad6a80  addiu v1,v1,0x4
80ad6a84  slt v0,a1,v1
80ad6a88  sw zero,0x0(a0)
80ad6a8c  beq v0,zero,0x80ad6a80
80ad6a90  _addiu a0,a0,0x4
80ad6a94  clear v1
80ad6a98  lw ra,0x10(sp)
80ad6a9c  move v0,v1
80ad6aa0  jr ra
80ad6aa4  _addiu sp,sp,0x18
80ad6aa8  li v0,0x1
80ad6aac  bne a1,v0,0x80ad6a98
80ad6ab0  _clear v1
80ad6ab4  lui a0,0x80b4
80ad6ab8  lw a0,-0x6320(a0)
80ad6abc  beq a0,zero,0x80ad6a9c
80ad6ac0  _lw ra,0x10(sp)
80ad6ac4  jal 0x80ad6818
80ad6ac8  _nop
80ad6acc  j 0x80ad6a98
80ad6ad0  _clear v1
