# XBB-406 selector-27/29 expected-pixel adjudication

The earlier approved expected `0x00109a22` was derived with the wrong old RGB value. The actual fixture
has old pixel `0x00100080` and flat RGB `0xf800`.

Direct ARM disassembly of `ScreenBlitter_Blend50Rgb565` at 0x000c7e44 confirms:
- 0x000c7e7c/0x000c7e80: `bic r3,#0x820` and `bic r3,#1`, equivalent to masking with 0xf7de;
- 0x000c7e8c and 0x000c7ebc: arithmetic right shift by one for both components;
- 0x000c7ec4: add the two masked/halved values.

Calculation:
- old RGB `0x0080 & 0xf7de = 0x0080`, >>1 = 0x0040;
- source `0xf800 & 0xf7de = 0xf000`, >>1 = 0x7800;
- blended RGB = 0x7840; old high half 0x0010 is preserved, so full pixel = 0x00107840.

A0 accepts 0x00107840 for selectors 27 and 29. Generic selector 77 still fails the masked-depth test and
preserves 0x00100080. The separate selector formula fix now includes blendMode when detail is absent;
the unmasked depth comparison itself passes. Full listing is cached at `.agent_work/arm/raster/000c7e44.asm`.
