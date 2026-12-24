$ mipsel-linux-gnu-objdump -d -C --disassemble=s2d::Engine::Resume() Other/S2DSDK/sdk/lib/s2d.a
In archive Other/S2DSDK/sdk/lib/s2d.a:

s2dbase_audio.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_deviceconfig.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_exit.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_io.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_timer.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_video.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_image.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_int64.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZNK3s2d5Int64geERKS0_:

Disassembly of section .gnu.linkonce.t._ZNK3s2d6Uint64geERKS0_:

s2dbase_log.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_math.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_string.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dcore_draw2d.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d6Draw2D12CounDrawFuncEb:

s2dcore_draw2d_overlay.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5Pixel8Blend_32ERKS0_h:

s2dcore_texture.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dmath_color3.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_color4.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_fastfloat.o:     file format elf32-tradlittlemips


s2dmath_fixpoint.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_util.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dengine_engine.o:     file format elf32-tradlittlemips


Disassembly of section .text:

000005f0 <s2d::Engine::Resume()>:
 5f0:	27bdffe8 	addiu	sp,sp,-24
 5f4:	afbf0014 	sw	ra,20(sp)
 5f8:	afb00010 	sw	s0,16(sp)
 5fc:	00808021 	move	s0,a0
 600:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 604:	8c840018 	lw	a0,24(a0)
 608:	8e030030 	lw	v1,48(s0)
 60c:	ac620008 	sw	v0,8(v1)
 610:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 614:	8e040018 	lw	a0,24(s0)
 618:	24020001 	li	v0,1
 61c:	ae020004 	sw	v0,4(s0)
 620:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 624:	8e040028 	lw	a0,40(s0)
 628:	8fbf0014 	lw	ra,20(sp)
 62c:	8fb00010 	lw	s0,16(sp)
 630:	03e00008 	jr	ra
 634:	27bd0018 	addiu	sp,sp,24

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_input.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_screenshader.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD1Ev:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD0Ev:

s2dengine_stringres.o:     file format elf32-tradlittlemips


Disassembly of section .text:

$ mipsel-linux-gnu-objdump -d -C --disassemble=s2d::Engine::Start() Other/S2DSDK/sdk/lib/s2d.a
In archive Other/S2DSDK/sdk/lib/s2d.a:

s2dbase_audio.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_deviceconfig.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_exit.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_io.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_timer.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_video.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_image.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_int64.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZNK3s2d5Int64geERKS0_:

Disassembly of section .gnu.linkonce.t._ZNK3s2d6Uint64geERKS0_:

s2dbase_log.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_math.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_string.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dcore_draw2d.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d6Draw2D12CounDrawFuncEb:

s2dcore_draw2d_overlay.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5Pixel8Blend_32ERKS0_h:

s2dcore_texture.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dmath_color3.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_color4.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_fastfloat.o:     file format elf32-tradlittlemips


s2dmath_fixpoint.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_util.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dengine_engine.o:     file format elf32-tradlittlemips


Disassembly of section .text:

00000554 <s2d::Engine::Start()>:
 554:	27bdffe8 	addiu	sp,sp,-24
 558:	afbf0014 	sw	ra,20(sp)
 55c:	afb00010 	sw	s0,16(sp)
 560:	8c820004 	lw	v0,4(a0)
 564:	1440000a 	bnez	v0,590 <s2d::Engine::Start()+0x3c>
 568:	00808021 	move	s0,a0
 56c:	3c040000 	lui	a0,0x0
 570:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 574:	2484008c 	addiu	a0,a0,140
 578:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 57c:	8e040018 	lw	a0,24(s0)
 580:	24020001 	li	v0,1
 584:	ae020004 	sw	v0,4(s0)
 588:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 58c:	8e04002c 	lw	a0,44(s0)
 590:	8fbf0014 	lw	ra,20(sp)
 594:	8fb00010 	lw	s0,16(sp)
 598:	03e00008 	jr	ra
 59c:	27bd0018 	addiu	sp,sp,24

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_input.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_screenshader.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD1Ev:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD0Ev:

s2dengine_stringres.o:     file format elf32-tradlittlemips


Disassembly of section .text:

$ mipsel-linux-gnu-objdump -d -C --disassemble=s2d::Engine::Stop() Other/S2DSDK/sdk/lib/s2d.a
In archive Other/S2DSDK/sdk/lib/s2d.a:

s2dbase_audio.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_deviceconfig.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_exit.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_io.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_timer.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_video.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_image.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_int64.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZNK3s2d5Int64geERKS0_:

Disassembly of section .gnu.linkonce.t._ZNK3s2d6Uint64geERKS0_:

s2dbase_log.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_math.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_string.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dcore_draw2d.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d6Draw2D12CounDrawFuncEb:

s2dcore_draw2d_overlay.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5Pixel8Blend_32ERKS0_h:

s2dcore_texture.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dmath_color3.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_color4.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_fastfloat.o:     file format elf32-tradlittlemips


s2dmath_fixpoint.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_util.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dengine_engine.o:     file format elf32-tradlittlemips


Disassembly of section .text:

000005a8 <s2d::Engine::Stop()>:
 5a8:	27bdffe8 	addiu	sp,sp,-24
 5ac:	afbf0014 	sw	ra,20(sp)
 5b0:	afb00010 	sw	s0,16(sp)
 5b4:	8c820004 	lw	v0,4(a0)
 5b8:	10400009 	beqz	v0,5e0 <s2d::Engine::Stop()+0x38>
 5bc:	00808021 	move	s0,a0
 5c0:	3c040000 	lui	a0,0x0
 5c4:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 5c8:	248400a0 	addiu	a0,a0,160
 5cc:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 5d0:	8e040018 	lw	a0,24(s0)
 5d4:	0c000000 	jal	0 <s2d::Engine::Engine(void**)>
 5d8:	8e040028 	lw	a0,40(s0)
 5dc:	ae000004 	sw	zero,4(s0)
 5e0:	8fbf0014 	lw	ra,20(sp)
 5e4:	8fb00010 	lw	s0,16(sp)
 5e8:	03e00008 	jr	ra
 5ec:	27bd0018 	addiu	sp,sp,24

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_input.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_screenshader.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD1Ev:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD0Ev:

s2dengine_stringres.o:     file format elf32-tradlittlemips


Disassembly of section .text:

$ mipsel-linux-gnu-objdump -d -C --disassemble=s2d::AudioPlayer::Pause() Other/S2DSDK/sdk/lib/s2d.a
In archive Other/S2DSDK/sdk/lib/s2d.a:

s2dbase_audio.o:     file format elf32-tradlittlemips


Disassembly of section .text:

00000800 <s2d::AudioPlayer::Pause()>:
 800:	03e00008 	jr	ra
 804:	00000000 	nop

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_deviceconfig.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_exit.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_io.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_timer.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_video.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_image.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_int64.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZNK3s2d5Int64geERKS0_:

Disassembly of section .gnu.linkonce.t._ZNK3s2d6Uint64geERKS0_:

s2dbase_log.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_math.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_string.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dcore_draw2d.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d6Draw2D12CounDrawFuncEb:

s2dcore_draw2d_overlay.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5Pixel8Blend_32ERKS0_h:

s2dcore_texture.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dmath_color3.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_color4.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_fastfloat.o:     file format elf32-tradlittlemips


s2dmath_fixpoint.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_util.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dengine_engine.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_input.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_screenshader.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD1Ev:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD0Ev:

s2dengine_stringres.o:     file format elf32-tradlittlemips


Disassembly of section .text:

$ mipsel-linux-gnu-objdump -d -C --disassemble=s2d::AudioPlayer::Resume() Other/S2DSDK/sdk/lib/s2d.a
In archive Other/S2DSDK/sdk/lib/s2d.a:

s2dbase_audio.o:     file format elf32-tradlittlemips


Disassembly of section .text:

00000808 <s2d::AudioPlayer::Resume()>:
 808:	03e00008 	jr	ra
 80c:	00000000 	nop

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_deviceconfig.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_exit.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_io.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_timer.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_video.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_image.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dbase_int64.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZNK3s2d5Int64geERKS0_:

Disassembly of section .gnu.linkonce.t._ZNK3s2d6Uint64geERKS0_:

s2dbase_log.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_math.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dbase_string.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dcore_draw2d.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d6Draw2D12CounDrawFuncEb:

s2dcore_draw2d_overlay.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelpLERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5PixelmIERKS0_:

Disassembly of section .gnu.linkonce.t._ZN3s2d5Pixel8Blend_32ERKS0_h:

s2dcore_texture.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dmath_color3.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_color4.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_fastfloat.o:     file format elf32-tradlittlemips


s2dmath_fixpoint.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dmath_util.o:     file format elf32-tradlittlemips


Disassembly of section .text:

s2dengine_engine.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_input.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d7NullLogEPKcz:

s2dengine_screenshader.o:     file format elf32-tradlittlemips


Disassembly of section .text:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD1Ev:

Disassembly of section .gnu.linkonce.t._ZN3s2d11BasicShaderD0Ev:

s2dengine_stringres.o:     file format elf32-tradlittlemips


Disassembly of section .text:
