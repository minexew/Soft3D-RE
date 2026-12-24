; program=/7days_a320.bin (7days_a320.bin)
; address=0x80ad6b1c; function=AppMain; body=0x80ad6b1c..0x80ad6b93
; language=MIPS:LE:32:default; endian=little; loaded_decoder=mips32le.sla
; source=Raw_Binaries/7days_a320.bin; sha256=040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234
; tool=disassemble_function(program=/7days_a320.bin,address=0x80ad6b1c)
; A leading underscore is Ghidra's delay-slot marker in this listing.
80ad6b1c  addiu sp,sp,-0x20
80ad6b20  sw s1,0x14(sp)
80ad6b24  sw ra,0x1c(sp)
80ad6b28  sw s2,0x18(sp)
80ad6b2c  sw s0,0x10(sp)
80ad6b30  move s1,a0
80ad6b34  beq a0,zero,0x80ad6b7c
80ad6b38  _clear v0
80ad6b3c  clear s0
80ad6b40  li s2,0x1
80ad6b44  clear a0
80ad6b48  jal 0x80ad6efc
80ad6b4c  _addiu s0,s0,0x1
80ad6b50  beq v0,s2,0x80ad6b60
80ad6b54  _sltiu v1,s0,0xa
80ad6b58  bne v1,zero,0x80ad6b48
80ad6b5c  _clear a0
80ad6b60  bne v0,zero,0x80ad6b70
80ad6b64  _nop
80ad6b68  j 0x80ad6b68
80ad6b6c  _nop
80ad6b70  jal 0x80a003e8
80ad6b74  _move a0,s1
80ad6b78  li v0,0x1
80ad6b7c  lw ra,0x1c(sp)
80ad6b80  lw s2,0x18(sp)
80ad6b84  lw s1,0x14(sp)
80ad6b88  lw s0,0x10(sp)
80ad6b8c  jr ra
80ad6b90  _addiu sp,sp,0x20
