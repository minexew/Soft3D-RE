#!/usr/bin/env python3
import json
import struct
import sys
from pathlib import Path

from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, UcError
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP

ROOT = Path(__file__).resolve().parents[5]
WORK = Path(__file__).resolve().parent
RASTER = 0x02000000
PIXELS = 0x02020000
SELECTOR = 0x03000000
PIXEL_STUB = 0x03000100
PREPARE = 0x000CA29C
GET_PIXELS = 0x00071A5C
DESCRIPTOR = 0x0015B650 + 75 * 8
STOP = 0xDEADC0DE


def w32(uc, address, value):
    uc.mem_write(address, struct.pack("<I", value & 0xFFFFFFFF))


def branch(address, target):
    return 0xEA000000 | (((target - (address + 8)) >> 2) & 0x00FFFFFF)


def main():
    binary = (ROOT / "7DaysGhidra/out.bin").read_bytes()
    selector = (WORK / "selector.bin").read_bytes()
    pixels = (WORK / "pixels.bin").read_bytes()
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0, 0x04000000)
    uc.mem_write(0x8000, binary)
    uc.mem_write(SELECTOR, selector)
    uc.mem_write(PIXEL_STUB, pixels)
    uc.mem_write(GET_PIXELS, struct.pack("<I", 0xE51FF004) + struct.pack("<I", PIXEL_STUB))
    w32(uc, DESCRIPTOR, SELECTOR)
    w32(uc, DESCRIPTOR + 4, 0)

    vertices = [(1, 1), (1, 4), (4, 4)]
    for index, (x, y) in enumerate(vertices):
        base = RASTER + 0x08 + index * 0x18
        for offset, value in ((0x00, x), (0x04, y), (0x08, 0x1000), (0x0C, 0),
                              (0x10, 0), (0x14, 0x0F00)):
            w32(uc, base + offset, value)
    w32(uc, RASTER + 0x220, 6)
    w32(uc, RASTER + 0x1E48, 0xF800)
    uc.mem_write(RASTER + 0x1E4A, b"\x01\x01\x00\x00\x00\x00")
    uc.mem_write(PIXELS, struct.pack("<I", 0x00001111) * 36)

    uc.reg_write(UC_ARM_REG_R0, RASTER)
    uc.reg_write(UC_ARM_REG_SP, 0x01000000)
    uc.reg_write(UC_ARM_REG_LR, STOP)
    uc.emu_start(0x000C8310, STOP, count=1000000)
    uc.reg_write(UC_ARM_REG_R0, RASTER)
    uc.reg_write(UC_ARM_REG_R1, 1)
    uc.reg_write(UC_ARM_REG_SP, 0x01000000)
    uc.reg_write(UC_ARM_REG_LR, STOP)
    print("GetPixels patch", uc.mem_read(GET_PIXELS, 4).hex())
    print("Pixel stub", uc.mem_read(PIXEL_STUB, 12).hex())
    history = []

    def trace(_uc, address, _size, _user):
        history.append(address)
        if len(history) > 40:
            history.pop(0)

    uc.hook_add(UC_HOOK_CODE, trace)
    try:
        uc.emu_start(PREPARE, STOP, count=1000000)
    except UcError as error:
        print(f"Unicorn error: {error}; PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}", file=sys.stderr)
        print("Trace: " + ", ".join(f"0x{address:08x}" for address in history), file=sys.stderr)
        print(f"LR=0x{uc.reg_read(UC_ARM_REG_LR):08x} SP=0x{uc.reg_read(UC_ARM_REG_SP):08x} R0=0x{uc.reg_read(UC_ARM_REG_R0):08x}", file=sys.stderr)
        raise

    words = list(struct.unpack("<36I", uc.mem_read(PIXELS, 36 * 4)))
    print("Final trace", ", ".join(f"0x{address:08x}" for address in history[-12:]))
    for offset in (0x1F4, 0x310, 0x1D9C, 0x1E5C, 0x1E60, 0x1DC0, 0x1E34):
        print(f"Raster+0x{offset:x} = 0x{struct.unpack('<I', uc.mem_read(RASTER + offset, 4))[0]:08x}")
    result = {
        "entry": "Raster_PrepareTriangle(0x000ca29c, recomputeArea=1)",
        "vertices": [{"x": x, "y": y, "inverseDepth": 0x1000, "intensity": 0x0F00}
                     for x, y in vertices],
        "pixels": [f"0x{word:08x}" for word in words],
        "colored": [{"x": index % 6, "y": index // 6, "pixel": f"0x{word:08x}"}
                    for index, word in enumerate(words) if (word & 0xFFFF) == 0xF800],
    }
    (WORK / "native_triangle_case.json").write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result["colored"], indent=2))


if __name__ == "__main__":
    main()
