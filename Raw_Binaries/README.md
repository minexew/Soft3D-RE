# Raw binaries

**This directory contains raw Soft3D binaries, ready for analysis and disassembly/decompilation.**

First problem you'll likely encounter if you try to reverse engineer a Soft3D binary is that your RE platform won't be able to load executables directly (e.g. because of compression). Hence, this directory contains raw text section binaries that are ready for disassembling and analysis.

Extended information (such as full header dumps, import tables and relocation tables are contained in respective binary .log file).

|Binary|Original file|Original format|Version|Architecture|Image base|Entry point|Entry point (File)|
|------|-------------|---------------|-------|------------|----------|-----------|------------------|
|7days_Symbian3rd.bin|Symbian3rd.exe|E32Image (deflate compressed)|Symbian S60v3 (9.3) 7 Days Salvation (Full Game)|ARM:LE:32:v5t|0x00008000|0x00139BBC|0x00131BBC|
|7days_a320.bin|7Days_b20081217.app|CCDL RAWD|Dingoo A320 build 2008-12-17 (English)|MIPS:LE:32:default|0x80A00000|0x80AD6A20|0x000D6A20|

`7days_a320.spk` is the complete 3,216-entry SPK archive appended at offset `0x150000` in the same
A320 APP. See `Reverse_Docs/analysis/a320_entry_point_analysis.md` for the container layout, BSS range,
exports, import map, hashes, and startup chain.
