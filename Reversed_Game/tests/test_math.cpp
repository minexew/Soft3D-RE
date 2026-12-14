#include "soft3d/Color.hpp"
#include "soft3d/Fixed.hpp"
#include "soft3d/Endian.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

void CheckVec2(const soft3d::Vec2& actual, const soft3d::Vec2& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y, line);
}

void CheckVec3(const soft3d::Vec3& actual, const soft3d::Vec3& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z, line);
}

void CheckVec4(const soft3d::Vec4& actual, const soft3d::Vec4& expected, int line)
{
    Check(actual.x == expected.x && actual.y == expected.y && actual.z == expected.z &&
          actual.w == expected.w, line);
}

#define CHECK_VEC2(actual, ...) CheckVec2((actual), soft3d::Vec2 __VA_ARGS__, __LINE__)
#define CHECK_VEC3(actual, ...) CheckVec3((actual), soft3d::Vec3 __VA_ARGS__, __LINE__)
#define CHECK_VEC4(actual, ...) CheckVec4((actual), soft3d::Vec4 __VA_ARGS__, __LINE__)

constexpr soft3d::Fixed one = soft3d::fixedOne;

void TestScalars()
{
    CHECK(soft3d::IntPow(-2, -3) == 0);
    CHECK(soft3d::IntPow(-2, -1) == 0);
    CHECK(soft3d::IntPow(-2, 0) == 1);
    CHECK(soft3d::IntPow(-2, 3) == -8);
    CHECK(soft3d::IntPow(0, -3) == 0);
    CHECK(soft3d::IntPow(0, 0) == 1);
    CHECK(soft3d::IntPow(1, -3) == 1);
    CHECK(soft3d::IntPow(-1, -3) == -1);
    CHECK(soft3d::IntPow(2, -3) == 0);
    CHECK(soft3d::IntPow(2, 10) == 1024);
    CHECK(soft3d::IntPow(0x10000, 2) == 0);
    CHECK(soft3d::IntPow(0x10000, -2) == 0);
    CHECK(soft3d::IntPow(0x10001, 2) == 0x20001);

    CHECK(soft3d::AddFixed(std::numeric_limits<int32_t>::max(), 1) ==
          std::numeric_limits<int32_t>::min());
    CHECK(soft3d::SubtractFixed(std::numeric_limits<int32_t>::min(), 1) ==
          std::numeric_limits<int32_t>::max());
    CHECK(soft3d::NegateFixed(std::numeric_limits<int32_t>::min()) ==
          std::numeric_limits<int32_t>::min());
    CHECK(soft3d::AbsFixed(std::numeric_limits<int32_t>::min()) ==
          std::numeric_limits<int32_t>::min());
    CHECK(soft3d::FixedMultiply(one, one) == one);
    CHECK(soft3d::FixedMultiply(0x18000, 0x18000) == 0x24000);
    CHECK(soft3d::FixedMultiply(-0x18000, 0x18000) == -0x24000);
    CHECK(soft3d::FixedMultiply(0x12345678, 0x01020304) == 0x58f60ac4);
    // XBB-285: ARM SMULL/LSR/OR selects product bits 16..47, including wrapped extremes.
    CHECK(soft3d::FixedMultiply(std::numeric_limits<int32_t>::max(),
                                std::numeric_limits<int32_t>::max()) == -one);
    CHECK(soft3d::FixedMultiply(std::numeric_limits<int32_t>::min(), one) ==
          static_cast<soft3d::Fixed>(0x80000000U));
    CHECK(soft3d::FixedMultiply(46341, 46341) == 0x8000);
    CHECK(soft3d::FixedMultiply(std::numeric_limits<int32_t>::min(),
                                std::numeric_limits<int32_t>::min()) == 0);
    CHECK(soft3d::FixedMultiply(std::numeric_limits<int32_t>::min(), -1) == 0x8000);

    CHECK(soft3d::FixedDivide(0, 0) == 0);
    CHECK(soft3d::FixedDivide(1, 0) == 0);
    CHECK(soft3d::FixedDivide(one, one) == one);
    CHECK(soft3d::FixedDivide(1, one) == 0);
    CHECK(soft3d::FixedDivide(1, -one) == 0);
    CHECK(soft3d::FixedDivide(1, 0xffff) == 1);
    CHECK(soft3d::FixedDivide(2, 0x10001) == 1);
    CHECK(soft3d::FixedDivide(2, -0x10001) == -1);
    CHECK(soft3d::FixedDivide(2, one) == 2);
    CHECK(soft3d::FixedDivide(3, one) == 3);
    CHECK(soft3d::FixedDivide(one, 1) == 1);
    CHECK(soft3d::FixedDivide(one, -1) == -1);
    CHECK(soft3d::FixedDivide(0x10001, 1) == 0x10001);
    CHECK(soft3d::FixedDivide(0x10001, -1) == -0x10001);
    CHECK(soft3d::FixedDivide(0x12345678, 1) == 0x56781234);
    CHECK(soft3d::FixedDivide(0x40000000, 0x4000) == 1);
    CHECK(soft3d::FixedDivide(0x4000, 0x40000000) == 0);
    CHECK(soft3d::FixedDivide(std::numeric_limits<int32_t>::min(), 1) == -0x8000);
    CHECK(soft3d::FixedDivide(std::numeric_limits<int32_t>::min(), -1) == 0x8000);
    CHECK(soft3d::FixedDivide(std::numeric_limits<int32_t>::max(), 1) == -32769);
    CHECK(soft3d::FixedDivide(std::numeric_limits<int32_t>::min(), 0x8000) == -1);

    CHECK(soft3d::ShiftLeftFixed(1, 0) == 1);
    CHECK(soft3d::ShiftLeftFixed(1, 31) == std::numeric_limits<int32_t>::min());
    CHECK(soft3d::ShiftLeftFixed(1, 32) == 0);
    CHECK(soft3d::ShiftLeftFixed(1, 33) == 0);
    CHECK(soft3d::ShiftLeftFixed(1, 255) == 0);
    CHECK(soft3d::ShiftLeftFixed(1, 256) == 1);
    CHECK(soft3d::ShiftLeftFixed(1, 257) == 2);
    CHECK(soft3d::ShiftLeftFixed(1, 511) == 0);
    CHECK(soft3d::ShiftLeftFixed(1, 512) == 1);
    CHECK(soft3d::ShiftLeftFixed(-1, 32) == 0);
    CHECK(soft3d::ShiftLeftFixed(-1, 257) == -2);
    CHECK(soft3d::ShiftRightFixed(1, 31) == 0);
    CHECK(soft3d::ShiftRightFixed(1, 32) == 0);
    CHECK(soft3d::ShiftRightFixed(-1, 32) == -1);
    CHECK(soft3d::ShiftRightFixed(-3, 33) == -1);
    CHECK(soft3d::ShiftRightFixed(-1, 255) == -1);
    CHECK(soft3d::ShiftRightFixed(-3, 256) == -3);
    CHECK(soft3d::ShiftRightFixed(-3, 257) == -2);
    CHECK(soft3d::ShiftRightFixed(-3, 512) == -3);

    CHECK(soft3d::FixedToInt(0x18000) == 1);
    CHECK(soft3d::FixedToInt(-0x18000) == -2);
    CHECK(soft3d::FixedToInt(std::numeric_limits<int32_t>::max()) == 32767);
    CHECK(soft3d::FixedToInt(std::numeric_limits<int32_t>::min()) == -32768);
    CHECK(soft3d::FixedToIntCeil(0x18000) == 2);
    CHECK(soft3d::FixedToIntCeil(-0x18000) == -1);
    CHECK(soft3d::FixedToIntCeil(one) == 1);
    CHECK(soft3d::FixedToIntCeil(-one) == -1);
    CHECK(soft3d::FixedToIntCeil(std::numeric_limits<int32_t>::max()) == -32768);
    CHECK(soft3d::FixedToUnsignedByte(0x12345678) == 0x34);
    CHECK(soft3d::FixedToUnsignedByte(-one) == 0xff);
    CHECK(soft3d::FixedToUnsignedByte(std::numeric_limits<int32_t>::min()) == 0);
    CHECK(soft3d::FixedToAngle(0x12345678) == 0x1234);
    CHECK(soft3d::FixedToAngle(static_cast<soft3d::Fixed>(0xffff0000U)) == -1);
    CHECK(soft3d::FixedToAngle(std::numeric_limits<int32_t>::min()) == -32768);
    CHECK(soft3d::FixedToAngle(0xffff) == 0);

    CHECK(soft3d::FixedReciprocalQuarter(one) == one);
    CHECK(soft3d::FixedReciprocalQuarter(-one) == -one);
    CHECK(soft3d::FixedReciprocalQuarter(0) == 0);
    CHECK(soft3d::FixedReciprocalQuarter(1) == 0);
    CHECK(soft3d::FixedReciprocalQuarter(std::numeric_limits<int32_t>::max()) == 2);
    CHECK(soft3d::FixedReciprocalQuarter(std::numeric_limits<int32_t>::min()) == -2);

    constexpr uint32_t inputs[] = {
        0, 1, 0xffff, 0x10000, 0x3ffff, 0x40000, 0xfffff, 0x100000,
        0x3fffff, 0x400000, 0xffffff, 0x1000000, 0x3ffffff, 0x4000000,
        0x7fffffff, 0x80000000, 0xffffffff,
    };
    constexpr soft3d::Fixed expected16[] = {
        -4, 0, 65536, 65536, 16384, 16384, 4096, 4096, 1024,
        1024, 256, 256, 64, 64, 16, 2097151, 16,
    };
    constexpr soft3d::Fixed expected17[] = {
        -2, -2, 65538, 65536, 16384, 16384, 4096, 4096, 1024,
        1024, 256, 256, 128, 16777215, 128, 16777215, 128,
    };
    for (std::size_t index = 0; index < std::size(inputs); ++index) {
        CHECK(soft3d::FixedReciprocalUnsigned16(inputs[index]) == expected16[index]);
        CHECK(soft3d::FixedReciprocalUnsigned17(inputs[index]) == expected17[index]);
    }
    CHECK(soft3d::FixedReciprocalUnsigned16(0x10001) == one);
    CHECK(soft3d::FixedReciprocalUnsigned16(0x40001) == 0x4000);
    CHECK(soft3d::FixedReciprocalUnsigned16(0x100001) == 0x1000);
    CHECK(soft3d::FixedReciprocalUnsigned16(0x400001) == 0x400);
    CHECK(soft3d::FixedReciprocalUnsigned16(0x1000001) == 0x100);
    CHECK(soft3d::FixedReciprocalUnsigned16(0x4000001) == 0x40);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x1ffff) == 0x8000);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x20000) == 0x8000);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x7ffff) == 0x2000);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x80000) == 0x2000);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x1fffff) == 0x800);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x200000) == 0x800);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x7fffff) == 0x200);
    CHECK(soft3d::FixedReciprocalUnsigned17(0x800000) == 0x200);
    CHECK(soft3d::FixedReciprocalSigned16(0) == 4);
    CHECK(soft3d::FixedReciprocalSigned17(0) == 2);
    CHECK(soft3d::FixedReciprocalSigned16(-1) == 0);
    CHECK(soft3d::FixedReciprocalSigned17(-1) == 2);
    CHECK(soft3d::FixedReciprocalSigned16(-0x40000) == -16384);
    CHECK(soft3d::FixedReciprocalSigned17(-0x40000) == -16384);
    CHECK(soft3d::FixedReciprocalSigned16(std::numeric_limits<int32_t>::min()) == -2097151);
    CHECK(soft3d::FixedReciprocalSigned17(std::numeric_limits<int32_t>::min()) == -16777215);
    CHECK(soft3d::FixedReciprocalSigned17(0x2000000) == 0x00ffffff);
    CHECK(soft3d::FixedReciprocalSigned17(0x3200000) == 0xe3);
    CHECK(soft3d::FixedReciprocalSigned17(std::numeric_limits<int32_t>::max()) == 0x80);

    struct RootCase {
        soft3d::Fixed input;
        soft3d::Fixed sqrt;
        soft3d::Fixed inverseSqrt;
    };
    constexpr RootCase rootCases[] = {
        {0, 0, 0x1fffc}, {1, 0x100, 0x1fffc}, {0x100, 0x1000, 0x1fffc},
        {0x4000, 0x8000, 0x1fffc}, {0x4001, 0x8000, 0x1fffc},
        {0xffff, one, 0x10004}, {one, one, one}, {0x10001, one, one},
        {0x12345678, 0x444400, 0x3c0}, {0x40000000, 0x800000, 0x200},
        {0x7fffffff, 0xb50500, 0x168},
        {std::numeric_limits<int32_t>::min(), 0, 0x1fffc}, {-1, 0, 0x1fffc},
    };
    for (const RootCase& test : rootCases) {
        CHECK(soft3d::FixedSqrt(test.input) == test.sqrt);
        CHECK(soft3d::FixedInverseSqrt(test.input) == test.inverseSqrt);
    }

#ifndef SOFT3D_TRIG_USE_MATH
    CHECK(soft3d::FixedSin(0) == 0);
    CHECK(soft3d::FixedSin(0x400) == 0xb504);
    CHECK(soft3d::FixedSin(0x800) == 0xffff);
    CHECK(soft3d::FixedSin(0xc00) == 0xb504);
    CHECK(soft3d::FixedSin(0x1000) == 0);
    CHECK(soft3d::FixedSin(0x1001) == -50);
    CHECK(soft3d::FixedSin(0x1800) == -65535);
    CHECK(soft3d::FixedSin(0x2000) == 0);
    CHECK(soft3d::FixedSin(0x2345) == 0x9949);
    CHECK(soft3d::FixedSin(0xffff) == -50);
    CHECK(soft3d::FixedCos(0) == 0xffff);
    CHECK(soft3d::FixedCos(0x400) == 0xb504);
    CHECK(soft3d::FixedCos(0x800) == 0);
    CHECK(soft3d::FixedCos(0xc00) == -0xb504);
    CHECK(soft3d::FixedCos(0x1000) == -65535);
    CHECK(soft3d::FixedCos(0x1800) == 0);
    CHECK(soft3d::FixedCos(0x2000) == 0xffff);
    CHECK(soft3d::FixedCos(0x2345) == 0xcd08);
    CHECK(soft3d::FixedCos(static_cast<int16_t>(0xffff)) == 0xffff);
    CHECK(soft3d::FixedTan(0) == 0);
    CHECK(soft3d::FixedTan(0x400) == one);
    CHECK(soft3d::FixedTan(0x800) == std::numeric_limits<int32_t>::min() + 1);
    CHECK(soft3d::FixedTan(0x801) == static_cast<soft3d::Fixed>(0xfae820f2U));
    CHECK(soft3d::FixedTan(0xc00) == -one);
    CHECK(soft3d::FixedTan(0x1000) == 0);
    CHECK(soft3d::FixedTan(0x1001) == 50);
    CHECK(soft3d::FixedTan(0x1800) == std::numeric_limits<int32_t>::min() + 1);
    CHECK(soft3d::FixedTan(0x2345) == 0xbf63);
    CHECK(soft3d::FixedTan(0xffff) == -50);
#endif

    CHECK(soft3d::FixedArcTangent(0) == 0);
    CHECK(soft3d::FixedArcTangent(1) == 0);
    CHECK(soft3d::FixedArcTangent(-1) == 0x1fff);
    CHECK(soft3d::FixedArcTangent(0x8000) == 0x25c);
    CHECK(soft3d::FixedArcTangent(-0x8000) == 0x1da3);
    CHECK(soft3d::FixedArcTangent(one) == 0x41d);
    CHECK(soft3d::FixedArcTangent(-one) == 0x1be2);
    CHECK(soft3d::FixedArcTangent(2 * one) == 0x5a4);
    CHECK(soft3d::FixedArcTangent(-2 * one) == -9635);
    CHECK(soft3d::FixedArcTangent(std::numeric_limits<int32_t>::max()) == 0x800);
    CHECK(soft3d::FixedArcTangent(std::numeric_limits<int32_t>::min()) == -10239);
    CHECK(soft3d::FixedArcSine(0) == 0);
    CHECK(soft3d::FixedArcSine(1) == 0);
    CHECK(soft3d::FixedArcSine(-1) == -1);
    CHECK(soft3d::FixedArcSine(0x8000) == 0x2aa);
    CHECK(soft3d::FixedArcSine(-0x8000) == -683);
    CHECK(soft3d::FixedArcSine(one) == 0x716);
    CHECK(soft3d::FixedArcSine(-one) == -1815);
    CHECK(soft3d::FixedArcSine(2 * one) == 0x716);
    CHECK(soft3d::FixedArcSine(-2 * one) == -1815);
    CHECK(soft3d::FixedArcCosine(one) == 0xea);
    CHECK(soft3d::FixedArcCosine(-one) == 0xf17);
}

void TestColors()
{
    soft3d::Color4 color{-1, 0x8000, 0x10001, 0x20000};
    CHECK(&soft3d::Color4Clamp(color) == &color);
    CHECK_VEC4(color, {0, 0x8000, one, one});
    CHECK_VEC4(soft3d::Color4Negate({0, 0x8000, one, 0x20000}),
               {one, 0x8000, 0, -one});
    CHECK_VEC4(soft3d::Color4AdjustContrast({0, 0x4000, 0xc000, 0x12345}, 0x20000),
               {0, 0, one, one});
    CHECK_VEC4(soft3d::Color4AdjustContrast({0, 0x4000, 0xc000, 0x4000}, 0x20000),
               {0, 0, one, 0x4000});
    CHECK_VEC4(soft3d::Color4Lerp({0, 0x4000, 0x8000, 0xc000},
                                  {one, 0xc000, 0, 0x4000}, 0x8000),
               {0x8000, 0x8000, 0x4000, 0x8000});
    CHECK_VEC4(soft3d::Color4Lerp({0, 0x4000, 0x8000, 0xc000},
                                  {one, 0xc000, 0, 0x4000}, 0x20000),
               {one, one, 0, 0});
    color = {0, 0x4000, 0x8000, 0xc000};
    color = soft3d::Color4Lerp(color, {one, 0xc000, 0, 0x4000}, 0x8000);
    CHECK_VEC4(color, {0x8000, 0x8000, 0x4000, 0x8000});

    color = {-1, 0x8000, 0x10001, 0x20000};
    CHECK(&soft3d::Color4ClampRGB(color) == &color);
    CHECK_VEC4(color, {0, 0x8000, one, 0x20000});
    soft3d::Color4 output{1, 2, 3, 0x12345};
    const soft3d::Color4 input{0, 0x8000, one, 0x20000};
    CHECK(&soft3d::Color4NegateRGB(output, input) == &output);
    CHECK_VEC4(output, {one, 0x8000, 0, 0x12345});
    soft3d::Color4AdjustContrastRGB(output, {0, 0x4000, 0xc000, 0x4000}, 0x20000);
    CHECK_VEC4(output, {0, 0, one, 0x12345});
    soft3d::Color4AdjustSaturation(output, {one, 0, 0, 0x20000}, 0);
    CHECK_VEC4(output, {0x3666, 0x3666, 0x3666, one});
    output.w = 0x12345;
    soft3d::Color4AdjustSaturationRGB(output, {0, one, 0, 0x20000}, 0);
    CHECK_VEC4(output, {0xb724, 0xb724, 0xb724, 0x12345});
    output.w = 0x23456;
    soft3d::Color4LerpRGB(output, {0, 0x4000, 0x8000, 0xc000},
                          {one, 0xc000, 0, 0x4000}, 0x8000);
    CHECK_VEC4(output, {0x8000, 0x8000, 0x4000, 0x23456});

    CHECK(soft3d::PackRgb565(0xff, 0xff, 0xff) == 0xffff);
    CHECK(soft3d::PackRgb565(0x100, 0x100, 0x100) == 0);
    CHECK(soft3d::PackRgb565(0x123, 0x145, 0x167) == 0x222c);
    CHECK(soft3d::ExpandRgb565(0) == 0);
    CHECK(soft3d::ExpandRgb565(0xffff) == 0xf8fcf8);
    CHECK(soft3d::ExpandRgb565(0x07e0) == 0xfc00);
}

void TestEndian()
{
    const uint8_t bytes[] = {0x80, 0x01, 0x23, 0x45};
    CHECK(soft3d::Read16BE(bytes) == 0x8001);
    CHECK(soft3d::Read32BE(bytes) == 0x80012345U);
    CHECK(soft3d::Read32LE(bytes) == 0x45230180U);
    std::vector<uint8_t> output{0x5a};
    soft3d::Append16BE(output, 0x8001);
    CHECK(output == std::vector<uint8_t>({0x5a, 0x80, 0x01}));
}

soft3d::Matrix4 MakeTransform()
{
    soft3d::Matrix4 matrix = soft3d::Matrix4::Identity();
    matrix.values = {
        0x20000, 0x50000, 0x10000, 0,
        0x30000, 0x60000, 0x10000, 0,
        0x10000, 0x20000, 0x10000, 0,
        0x40000, 0x70000, 0x10000, one,
    };
    return matrix;
}

void TestVec2AndVec3()
{
    CHECK(soft3d::Dot(soft3d::Vec2{one, 2 * one}, soft3d::Vec2{3 * one, 4 * one}) == 11 * one);
    CHECK(soft3d::SquaredLength(soft3d::Vec2{3 * one, 4 * one}) == 25 * one);
    CHECK(soft3d::Length(soft3d::Vec2{3 * one, 4 * one}) == 5 * one);
    CHECK_VEC2(soft3d::Normalize(soft3d::Vec2{3 * one, 4 * one}), {39324, 52432});
    CHECK_VEC2(soft3d::Normalize(soft3d::Vec2{0, 0}), {0, 0});
    CHECK(soft3d::SquaredLength(soft3d::Vec2{0x70000000, 0x70000000}) == 0);

    const soft3d::Vec3 first{one, 2 * one, 3 * one};
    const soft3d::Vec3 second{4 * one, 5 * one, 6 * one};
    CHECK_VEC3(soft3d::Add(first, second), {5 * one, 7 * one, 9 * one});
    CHECK_VEC3(soft3d::Subtract(first, second), {-3 * one, -3 * one, -3 * one});
    CHECK_VEC3(soft3d::Scale(first, 0x8000), {0x8000, one, 0x18000});
    CHECK(soft3d::Dot(first, second) == 32 * one);
    CHECK(soft3d::SquaredLength(first) == 14 * one);
    CHECK(soft3d::Length(soft3d::Vec3{3 * one, 4 * one, 0}) == 5 * one);
    CHECK_VEC3(soft3d::Normalize(soft3d::Vec3{3 * one, 4 * one, 0}), {39324, 52432, 0});
    CHECK_VEC3(soft3d::Cross(soft3d::Vec3{one, 0, 0}, soft3d::Vec3{0, one, 0}),
               {0, 0, one});
#ifdef SOFT3D_TRIG_USE_MATH
    constexpr soft3d::Fixed trigOne = one;
#else
    constexpr soft3d::Fixed trigOne = 65535;
#endif
    CHECK_VEC3(soft3d::RotateX(soft3d::Vec3{0, one, 0}, 0x800), {0, 0, trigOne});
    CHECK_VEC3(soft3d::RotateY(soft3d::Vec3{0, 0, one}, 0x800), {trigOne, 0, 0});
    CHECK_VEC3(soft3d::RotateZ(soft3d::Vec3{one, 0, 0}, 0x800), {0, trigOne, 0});
#ifndef SOFT3D_TRIG_USE_MATH
    CHECK_VEC3(soft3d::Rotate(first, 0x1234, static_cast<uint16_t>(0xfedc), 0x2222),
               {-72702, 186400, -141769});
#endif

    soft3d::Matrix4 matrix = MakeTransform();
    soft3d::Vec2 vector2{0x8000, 0x4000};
    CHECK_VEC2(soft3d::Transform(matrix, vector2), {0x5c000, 0xb0000});
    CHECK_VEC2(soft3d::TransformDirection(matrix, vector2), {0x1c000, 0x40000});
    CHECK_VEC2(soft3d::TransformPerspective(matrix, vector2), {0x5c000, 0xb0000});
    vector2 = soft3d::Transform(matrix, vector2);
    CHECK_VEC2(vector2, {0x5c000, 0xb0000});
    vector2 = {0x8000, 0x4000};
    matrix.values[15] = 0x20000;
    CHECK_VEC2(soft3d::TransformPerspective(matrix, vector2), {0x2e000, 0x58000});
    matrix.values[15] = 0;
    CHECK_VEC2(soft3d::TransformPerspective(matrix, vector2), {0, 0});
    matrix.values[15] = 0x8000;
    CHECK_VEC2(soft3d::TransformPerspective(matrix, vector2), {0xb8000, 0x160000});

    const soft3d::Vec3 lerpStart{one, 2 * one, 3 * one};
    const soft3d::Vec3 lerpEnd{3 * one, 4 * one, 5 * one};
    CHECK_VEC3(soft3d::LerpVec3(lerpStart, lerpEnd, 0x8000), {2 * one, 3 * one, 4 * one});
    CHECK_VEC3(soft3d::LerpVec3(lerpStart, lerpEnd, -0x8000), {0, one, 2 * one});
    CHECK_VEC3(soft3d::LerpVec3(soft3d::Vec3{0, 0, 0}, soft3d::Vec3{1, 1, 1}, 0x8000), {0, 0, 0});
    CHECK_VEC3(soft3d::LerpVec3(soft3d::Vec3{0, 0, 0}, soft3d::Vec3{1, 1, 1}, -0x8000), {-1, -1, -1});
    CHECK_VEC3(soft3d::MultiplyComponents({2 * one, 3 * one, 4 * one}, 2 * one, 3 * one, 4 * one),
               {4 * one, 6 * one, 8 * one});
    CHECK_VEC3(soft3d::AddComponents({2 * one, 3 * one, 4 * one}, 2 * one, 3 * one, 4 * one),
               {4 * one, 5 * one, 6 * one});
    CHECK(soft3d::SquaredDistance({one, 2 * one, 3 * one}, {-one, 0, one}) == 12 * one);
    CHECK(soft3d::SquaredDistance({0x70000000, 0, 0}, {0, 0, 0}) == 0);
    CHECK_VEC3(soft3d::ShiftRight({-3, 4, -1}, 33), {-1, 0, -1});
    CHECK_VEC3(soft3d::ShiftRight({-3, 4, -1}, 256), {-3, 4, -1});

    matrix = MakeTransform();
    const soft3d::Vec3 vector3{0x8000, 0x4000, 0x2000};
    CHECK_VEC3(soft3d::Transform(matrix, vector3), {0x5e000, 0xb4000, 0x1e000});
    CHECK_VEC3(soft3d::TransformDirection(matrix, vector3), {0x1e000, 0x44000, 0xe000});
    CHECK_VEC3(soft3d::TransformPerspective(matrix, vector3), {0x5e000, 0xb4000, 0x1e000});
    matrix.values[15] = 0x20000;
    CHECK_VEC3(soft3d::TransformPerspective(matrix, vector3), {0x2f000, 0x5a000, 0xf000});
    matrix.values[15] = 0;
    CHECK_VEC3(soft3d::TransformPerspective(matrix, vector3), {0, 0, 0});
    matrix.values[15] = 0x8000;
    CHECK_VEC3(soft3d::TransformPerspective(matrix, vector3), {0xbc000, 0x168000, 0x3c000});

    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({one, 0, 0})) == 0xea);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({0, 0, one})) == 0x716);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({-one, 0, 0})) == 0xf16);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({0, 0, -one})) == 0x1716);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({0x8000, 0, 0x8000})) == 0x2aa);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({-0x8000, 0, 0x8000})) == 0xd56);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({-0x8000, 0, -0x8000})) == 0x12aa);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({0x8000, 0, -0x8000})) == 0x1d56);
    CHECK(static_cast<uint16_t>(soft3d::Vec3AngleXZ({one, 0, 0x8000})) == 0xea);
}

void CheckMatrix(const soft3d::Matrix4& actual,
                 const std::array<soft3d::Fixed, 16>& expected, int line)
{
    for (std::size_t index = 0; index < expected.size(); ++index) {
        if (actual.values[index] != expected[index]) {
            throw std::runtime_error("matrix check failed at line " + std::to_string(line) +
                                     ", index " + std::to_string(index) + ": actual " +
                                     std::to_string(actual.values[index]) + ", expected " +
                                     std::to_string(expected[index]));
        }
    }
}

#define CHECK_MATRIX(actual, ...) \
    CheckMatrix((actual), std::array<soft3d::Fixed, 16> __VA_ARGS__, __LINE__)

void TestMatrixCore()
{
    CHECK(soft3d::Determinant2x2(2 * one, 3 * one, 4 * one, 5 * one) == -2 * one);
    CHECK(soft3d::Determinant3x3(one, 0, 0, 0, one, 0, 0, 0, one) == one);
    CHECK(soft3d::Determinant3x3(2 * one, 0, 0, 0, 3 * one, 0, 0, 0, 4 * one) ==
          24 * one);

    const soft3d::Matrix4 values = soft3d::MatrixFromValues(
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    CHECK_MATRIX(values, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});
    CHECK_MATRIX(soft3d::AxesMatrix({1, 2, 3}, {4, 5, 6}, {7, 8, 9}),
                 {1, 4, 7, 0, 2, 5, 8, 0, 3, 6, 9, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::TranslationMatrix(one, 2 * one, 3 * one),
                 {one, 0, 0, 0, 0, one, 0, 0, 0, 0, one, 0,
                  one, 2 * one, 3 * one, one});
    CHECK_MATRIX(soft3d::ScaleMatrix(2 * one, 3 * one, 4 * one),
                 {2 * one, 0, 0, 0, 0, 3 * one, 0, 0, 0, 0, 4 * one, 0, 0, 0, 0, one});

    soft3d::Matrix4 matrix = values;
    CHECK(&soft3d::ScaleMatrix(matrix, 2 * one, 3 * one, 4 * one) == &matrix);
    CHECK_MATRIX(matrix, {2, 6, 12, 4, 10, 18, 28, 8, 18, 30, 44, 12, 26, 42, 60, 16});
    CHECK_MATRIX(soft3d::Transpose(values),
                 {1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16});
    soft3d::Matrix4 transpose3;
    CHECK(&soft3d::Transpose3x3(transpose3, values) == &transpose3);
    CHECK_MATRIX(transpose3, {1, 5, 9, 4, 2, 6, 10, 8,
                              3, 7, 11, 12, 13, 14, 15, 16});
    matrix = values;
    CHECK(&soft3d::Transpose3x3(matrix, matrix) == &matrix);
    CHECK_MATRIX(matrix, {1, 5, 9, 4, 2, 6, 10, 14,
                          3, 7, 11, 12, 13, 8, 15, 16});

#ifdef SOFT3D_TRIG_USE_MATH
    constexpr soft3d::Fixed trigOne = one;
    constexpr soft3d::Fixed trigOneSquared = one;
#else
    constexpr soft3d::Fixed trigOne = 65535;
    constexpr soft3d::Fixed trigOneSquared = 65534;
#endif
    CHECK_MATRIX(soft3d::RotateXMatrix(0x800),
                 {one, 0, 0, 0, 0, 0, trigOne, 0, 0, -trigOne, 0, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::RotateYMatrix(0x800),
                 {0, 0, -trigOne, 0, 0, one, 0, 0, trigOne, 0, 0, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::RotateZMatrix(0x800),
                 {0, trigOne, 0, 0, -trigOne, 0, 0, 0, 0, 0, one, 0, 0, 0, 0, one});
    matrix = values;
    soft3d::RotateZ(matrix, 0x800);
    CHECK_MATRIX(matrix, {-soft3d::FixedMultiply(2, trigOne), soft3d::FixedMultiply(1, trigOne), 3, 4,
                          -soft3d::FixedMultiply(6, trigOne), soft3d::FixedMultiply(5, trigOne), 7, 8,
                          -soft3d::FixedMultiply(10, trigOne), soft3d::FixedMultiply(9, trigOne), 11, 12,
                          -soft3d::FixedMultiply(14, trigOne), soft3d::FixedMultiply(13, trigOne), 15, 16});
    matrix = soft3d::Matrix4::Identity();
    soft3d::RotateX(matrix, 0x800);
    CHECK(matrix.values == soft3d::RotateXMatrix(0x800).values);
    matrix = soft3d::Matrix4::Identity();
    soft3d::RotateY(matrix, 0x800);
    CHECK(matrix.values == soft3d::RotateYMatrix(0x800).values);

    const soft3d::Matrix4 euler = soft3d::EulerMatrix(0x800, 0, 0);
    CHECK_MATRIX(euler, {0, 0, -trigOneSquared, 0, 0, trigOneSquared, 0, 0,
                         trigOneSquared, 0, 0, 0, 0, 0, 0, one});
    matrix = soft3d::Matrix4::Identity();
    CHECK(&soft3d::RotateEuler(matrix, 0x800, 0, 0) == &matrix);
    CHECK(matrix.values == euler.values);
    const soft3d::Matrix4 axis = soft3d::AxisRotationMatrix({one, 0, 0}, 0x800);
    CHECK_MATRIX(axis, {one, 0, 0, 0, 0, 0, -trigOne, 0, 0, trigOne, 0, 0, 0, 0, 0, one});
    matrix = soft3d::Matrix4::Identity();
    soft3d::RotateAxis(matrix, {one, 0, 0}, 0x800);
    CHECK(matrix.values == axis.values);

    const soft3d::Matrix4 translatedScale = soft3d::Multiply(
        soft3d::TranslationMatrix(one, 0, 0), soft3d::ScaleMatrix(2 * one, 2 * one, 2 * one));
    const soft3d::Matrix4 scaledTranslation = soft3d::Multiply(
        soft3d::ScaleMatrix(2 * one, 2 * one, 2 * one), soft3d::TranslationMatrix(one, 0, 0));
    CHECK_VEC3(soft3d::Transform(translatedScale, soft3d::Vec3{one, 0, 0}), {4 * one, 0, 0});
    CHECK_VEC3(soft3d::Transform(scaledTranslation, soft3d::Vec3{one, 0, 0}), {3 * one, 0, 0});
    CHECK_MATRIX(soft3d::LookAt({0, 0, 0}, {0, 0, one}, {0, one, 0}),
                 {one, 0, 0, 0, 0, one, 0, 0, 0, 0, one, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::LookAtNegativeZ({0, 0, 0}, {0, 0, one}, {0, one, 0}),
                 {-one, 0, 0, 0, 0, one, 0, 0, 0, 0, -one, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::LookAt({0, 0, 0}, {0, 0, one}, {-0x4000, -one, 0}),
                 {-63488, -15872, 0, 0, 15872, -63488, 0, 0,
                  0, 0, one, 0, 0, 0, 0, one});

    soft3d::Matrix4 general;
    general.values = {2 * one, 0, 0, 0, one, 3 * one, 0, 0,
                      0, one, 4 * one, 0, 5 * one, 6 * one, 7 * one, one};
    CHECK(soft3d::Determinant(general) == 0x180000);
    CHECK_MATRIX(soft3d::Inverse(general),
                 {32760, 0, 0, 0, -10920, 21840, 0, 0, 2730, -5460, 16380, 0,
                  -117390, -92820, -114660, 65520});
    CHECK_MATRIX(soft3d::Inverse(soft3d::Matrix4{}),
                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0});
    CHECK_MATRIX(soft3d::Inverse3x3(soft3d::ScaleMatrix(2 * one, 4 * one, 8 * one)),
                 {0x8000, 0, 0, 0, 0, 0x4000, 0, 0, 0, 0, 0x2000, 0, 0, 0, 0, 0});
    const soft3d::Matrix4 singular = soft3d::ScaleMatrix(0, 2 * one, 3 * one);
    CHECK(soft3d::Inverse3x3(singular).values == singular.values);

    CHECK_MATRIX(soft3d::ReflectionMatrix({0, one, 0, -2 * one}),
                 {one, 0, 0, 0, 0, -one, 0, 0, 0, 0, one, 0, 0, 4 * one, 0, one});
    CHECK_MATRIX(soft3d::PlaneProjectionMatrix({0, one, 0}, {0, one, 0, -2 * one}),
                 {one, 0, 0, 0, 0, 0, 0, 0, 0, 0, one, 0, 0, 2 * one, 0, one});
    CHECK_MATRIX(soft3d::QuaternionToMatrix({one, 0, 0, 0}),
                 {one, 0, 0, 0, 0, -one, 0, 0, 0, 0, -one, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::QuaternionRotationMatrix({0, 0, 0, 2 * one}),
                 {4 * one, 0, 0, 0, 0, 4 * one, 0, 0, 0, 0, 4 * one, 0, 0, 0, 0, 4 * one});
    matrix = soft3d::MatrixFromValues(1, 2, 3, 4, 5, 6, 7, 8,
                                      9, 10, 11, 12, 13, 14, 15, 16);
    CHECK(&soft3d::RotateQuaternion(matrix, {0, 0, 0, 2 * one}) == &matrix);
    CHECK_MATRIX(matrix, {4, 8, 12, 16, 20, 24, 28, 32,
                          36, 40, 44, 48, 13, 14, 15, 64});
}

void TestProjectionMatrices()
{
    CHECK_MATRIX(soft3d::OrthographicMatrix(4 * one, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, 0x4000, 0, 0, 0, -0x4000, one});
    CHECK_MATRIX(soft3d::OrthographicMatrixNegativeDepth(4 * one, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, -0x4000, 0, 0, 0, -0x4000, one});
    CHECK_MATRIX(soft3d::OrthographicMatrix(0, 0, one, one),
                 {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, one});
    CHECK_MATRIX(soft3d::OrthographicBoundsMatrix(-2 * one, 2 * one, -one, 3 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, 0x8000, 0, 0, 0, 0, 0x4000, 0,
                  0, -0x8000, -0x4000, one});
    CHECK_MATRIX(soft3d::OrthographicBoundsMatrixNegativeDepth(
                     -2 * one, 2 * one, -one, 3 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, 0x8000, 0, 0, 0, 0, -0x4000, 0,
                  0, -0x8000, -0x4000, one});
    CHECK_MATRIX(soft3d::PerspectiveTanMatrix(0x800, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, -0x14000, -one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::PerspectiveTanMatrixPositiveDepth(0x800, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, 0x14000, one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::PerspectiveMatrix(4 * one, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, 0x14000, one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::PerspectiveMatrixNegativeDepth(4 * one, 2 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, one, 0, 0, 0, 0, -0x14000, -one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::FrustumMatrix(-2 * one, 2 * one, -one, 3 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, 0x8000, 0, 0, 0, -0x8000, 0x14000, one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::FrustumMatrixNegativeDepth(
                     -2 * one, 2 * one, -one, 3 * one, one, 5 * one),
                 {0x8000, 0, 0, 0, 0, 0x8000, 0, 0, 0, 0x8000, -0x14000, -one,
                  0, 0, -0x14000, 0});
    CHECK_MATRIX(soft3d::ViewportMatrix(3, 5, 7, 9, 0x4000, 0x140000),
                 {0x30000, 0, 0, 0, 0, -0x40000, 0, 0, 0, 0, 0x13c000, 0,
                  0x60000, 0x90000, 0x4000, one});
}

void TestProjectionTransforms()
{
    const soft3d::Matrix4 identity = soft3d::Matrix4::Identity();
    const soft3d::Matrix4 translation = soft3d::TranslationMatrix(one, 2 * one, 3 * one);
    CHECK_VEC4(soft3d::TransformVec4(translation, {one, 2 * one, 3 * one, 2 * one}),
               {3 * one, 6 * one, 9 * one, 2 * one});
    CHECK_VEC4(soft3d::TransformInverse(translation, {one, 2 * one, 3 * one, one}),
               {one, 2 * one, 3 * one, -13 * one});
    CHECK_VEC3(soft3d::Project({one, 2 * one, 3 * one}, identity, identity, identity, identity),
               {0, 0, 0});
    CHECK_VEC3(soft3d::Project({0, 0, 0}, translation, translation, identity, identity),
               {0, 0, 0});
    CHECK_VEC3(soft3d::Unproject(soft3d::Project({one, 2 * one, 3 * one},
                                                 translation, translation, identity, identity),
                                 translation, translation, identity, identity),
               {-2 * one, -4 * one, -6 * one});
    soft3d::Matrix4 zero;
    CHECK_VEC3(soft3d::Project({one, 2 * one, 3 * one}, zero, identity, identity, identity),
               {0, 0, 0});
    CHECK_VEC3(soft3d::Unproject({one, 2 * one, 3 * one}, zero, identity, identity, identity),
               {0, 0, 0});

    const soft3d::Matrix4 projection = soft3d::PerspectiveMatrix(2 * one, 2 * one, one, 5 * one);
    const soft3d::Matrix4 viewport = soft3d::ViewportMatrix(0, 0, 320, 240, 0, one);
    CHECK_VEC3(soft3d::Project({0, 0, 2 * one}, identity, identity, projection, viewport),
               {0xa00000, 0x780000, 0x14000});
}

void TestVec4()
{
    const soft3d::Vec4 value{one, 2 * one, 3 * one, 4 * one};
    CHECK(soft3d::Dot(value, {4 * one, 3 * one, 2 * one, one}) == 20 * one);
    CHECK(soft3d::SquaredLength(value) == 30 * one);
    CHECK(soft3d::Length(value) == 358912);
    CHECK_VEC4(soft3d::NormalizeVec4(value), {11964, 23928, 35892, 47856});
    CHECK_VEC4(soft3d::NormalizeVec4({0, 0, 0, 0}), {0, 0, 0, 0});

    soft3d::Vec4 output{1, 2, 3, 4};
    CHECK(&soft3d::DivideVec4ByW(output, {one, 2 * one, 3 * one, one}) == &output);
    CHECK_VEC4(output, {1, 2, 3, 4});
    soft3d::DivideVec4ByW(output, {one, 2 * one, 3 * one, 2 * one});
    CHECK_VEC4(output, {0x8000, one, 0x18000, one});
    output = {one, 2 * one, 3 * one, 2 * one};
    soft3d::DivideVec4ByW(output, output);
    CHECK_VEC4(output, {0x8000, one, 0x18000, one});
    output = {1, 2, 3, 4};
    soft3d::DivideVec4ByW(output, {one, 2 * one, 3 * one, 0});
    CHECK_VEC4(output, {0, 0, 0, one});

    const soft3d::Vec4 e1{one, 0, 0, 0};
    const soft3d::Vec4 e2{0, one, 0, 0};
    const soft3d::Vec4 e3{0, 0, one, 0};
    CHECK_VEC4(soft3d::Cross3(e1, e2, e3), {0, 0, 0, -one});
    const soft3d::Vec4 cross = soft3d::Cross3(e1, e2, e3);
    CHECK(soft3d::Dot(cross, e1) == 0);
    CHECK(soft3d::Dot(cross, e2) == 0);
    CHECK(soft3d::Dot(cross, e3) == 0);
    CHECK_VEC4(soft3d::LerpVec4(e1, {-one, 0, 0, 0}, 0x8000), {0, 0, 0, 0});

    CHECK_VEC4(soft3d::NormalizeRobust({one, 0, 0, 2 * one}), {one, 0, 0, 2 * one});
    CHECK_VEC4(soft3d::NormalizeRobust({256, 0, 0, 512}), {32767, 0, 0, 65534});
    CHECK_VEC4(soft3d::NormalizeRobust({0x1000000, 0, 0, 0x2000000}),
               {one, 0, 0, 2 * one});
    CHECK_VEC4(soft3d::NormalizeRobust({0, 0, 0, 0}), {0, 0, 0, 0});
}

void TestQuaternions()
{
    CHECK_VEC4(soft3d::QuaternionIdentity(), {0, 0, 0, one});
    CHECK_VEC4(soft3d::QuaternionConjugate({one, 2 * one, 3 * one, 4 * one}),
               {-one, -2 * one, -3 * one, 4 * one});
    CHECK_VEC4(soft3d::QuaternionInverse(soft3d::QuaternionIdentity()), {0, 0, 0, one});
    CHECK_VEC4(soft3d::QuaternionInverse({0, 0, 0, 2 * one}), {0, 0, 0, one});
    CHECK_VEC4(soft3d::QuaternionInverse({0, 0, 0, 0}), {0, 0, 0, 0});

    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0x800), {0, 46340, 0, 46340});
#ifdef SOFT3D_TRIG_USE_MATH
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0x1000), {0, one, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, 2 * one, 0}, 0x1000), {0, 2 * one, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0), {0, 0, 0, one});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0x2000), {0, 0, 0, -one});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0, 0, 0), {0, 0, 0, one});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0x1000, 0, 0), {0, one, 0, 0});
#else
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0x1000), {0, 65535, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, 2 * one, 0}, 0x1000), {0, 131070, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0), {0, 0, 0, 65535});
    CHECK_VEC4(soft3d::QuaternionFromAxisAngle({0, one, 0}, 0x2000), {0, 0, 0, -65535});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0, 0, 0), {0, 0, 0, 65533});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0x1000, 0, 0), {0, 65533, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0, 0x1000, 0), {65533, 0, 0, 0});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0, 0, 0x1000), {0, 0, 65533, 0});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0x400, 0x800, 0xc00),
               {32766, -32767, 32767, 32766});
    CHECK_VEC4(soft3d::QuaternionFromEuler(0x1234, static_cast<int16_t>(0xfedc), 0x2222),
               {-14759, -61891, -4090, 15156});
#endif

    CHECK_VEC4(soft3d::QuaternionFromMatrix(soft3d::Matrix4::Identity()), {0, 0, 0, one});
    soft3d::Matrix4 matrix = soft3d::Matrix4::Identity();
    matrix.values[5] = -one;
    matrix.values[10] = -one;
    CHECK_VEC4(soft3d::QuaternionFromMatrix(matrix), {one, 0, 0, 0});
    matrix.values = {-one, 0, 0, 0, 0, one, 0, 0, 0, 0, -one, 0, 0, 0, 0, one};
    CHECK_VEC4(soft3d::QuaternionFromMatrix(matrix), {0, one, 0, 0});
    matrix.values = {-one, 0, 0, 0, 0, -one, 0, 0, 0, 0, one, 0, 0, 0, 0, one};
    CHECK_VEC4(soft3d::QuaternionFromMatrix(matrix), {0, 0, one, 0});

    matrix = soft3d::Matrix4::Identity();
    matrix.values[0] = 0x70000000;
    matrix.values[1] = one;
    matrix.values[4] = 0;
    matrix.values[5] = 0x70000000;
    matrix.values[10] = one - 6;
    CHECK_VEC4(soft3d::QuaternionFromMatrix(matrix), {256, 512, 0, 0});
    matrix.values[10] = one - 7;
    CHECK_VEC4(soft3d::QuaternionFromMatrix(matrix), {384, 2796202, 0, 0});

    CHECK_VEC4(soft3d::QuaternionLerp({one, 0, 0, 0}, {-one, 0, 0, 0}, 0x8000),
               {one, 0, 0, 0});
    CHECK_VEC4(soft3d::QuaternionLerp({one, 0, 0, 0}, {0, one, 0, 0}, 0x8000),
               {0x8000, 0x8000, 0, 0});

    soft3d::Vec3 axis;
    int16_t angle;
    soft3d::QuaternionToAxisAngle({0, 65535, 0, 0}, axis, angle);
    CHECK_VEC3(axis, {0, 65535, 0});
    CHECK(static_cast<uint16_t>(angle) == 0x1000);
    soft3d::QuaternionToAxisAngle({0, 0, 0, 65535}, axis, angle);
    CHECK_VEC3(axis, {0, one, 0});
    CHECK(static_cast<uint16_t>(angle) == 0x1d4);
    soft3d::QuaternionToAxisAngle({0, 0, 0, -one}, axis, angle);
    CHECK_VEC3(axis, {0, one, 0});
    CHECK(static_cast<uint16_t>(angle) == 0x1e2e);
}

} // namespace

int main()
{
    try {
        TestScalars();
        TestColors();
        TestEndian();
        TestVec2AndVec3();
        TestMatrixCore();
        TestProjectionMatrices();
        TestProjectionTransforms();
        TestVec4();
        TestQuaternions();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "fixed-point math API tests passed\n";
    return 0;
}
