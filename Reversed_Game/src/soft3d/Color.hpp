#pragma once

#include "soft3d/Fixed.hpp"

#include <cstdint>

namespace soft3d {

using Color4 = Vec4;

inline Color4& Color4Clamp(Color4& value)
{
    const auto clamp = [](Fixed component) {
        return component > fixedOne ? fixedOne : component < 0 ? 0 : component;
    };
    value.x = clamp(value.x);
    value.y = clamp(value.y);
    value.z = clamp(value.z);
    value.w = clamp(value.w);
    return value;
}

inline Color4 Color4Negate(const Color4& value)
{
    return {SubtractFixed(fixedOne, value.x), SubtractFixed(fixedOne, value.y),
            SubtractFixed(fixedOne, value.z), SubtractFixed(fixedOne, value.w)};
}

inline Color4 Color4AdjustContrast(const Color4& value, Fixed contrast)
{
    Color4 result{
        AddFixed(0x8000, FixedMultiply(SubtractFixed(value.x, 0x8000), contrast)),
        AddFixed(0x8000, FixedMultiply(SubtractFixed(value.y, 0x8000), contrast)),
        AddFixed(0x8000, FixedMultiply(SubtractFixed(value.z, 0x8000), contrast)),
        value.w
    };
    return Color4Clamp(result);
}

inline Color4& Color4AdjustSaturation(Color4& output, const Color4& input, Fixed saturation)
{
    const Fixed intensity = AddFixed(
        AddFixed(FixedMultiply(input.x, 0x3666), FixedMultiply(input.y, 0xb724)),
        FixedMultiply(input.z, 0x1275));
    output.x = AddFixed(intensity, FixedMultiply(SubtractFixed(input.x, intensity), saturation));
    output.y = AddFixed(intensity, FixedMultiply(SubtractFixed(input.y, intensity), saturation));
    output.z = AddFixed(intensity, FixedMultiply(SubtractFixed(input.z, intensity), saturation));
    output.w = input.w;
    return Color4Clamp(output);
}

inline Color4 Color4Lerp(const Color4& start, const Color4& end, Fixed fraction)
{
    Color4 result{
        AddFixed(start.x, FixedMultiply(SubtractFixed(end.x, start.x), fraction)),
        AddFixed(start.y, FixedMultiply(SubtractFixed(end.y, start.y), fraction)),
        AddFixed(start.z, FixedMultiply(SubtractFixed(end.z, start.z), fraction)),
        AddFixed(start.w, FixedMultiply(SubtractFixed(end.w, start.w), fraction))
    };
    return Color4Clamp(result);
}

inline Color4& Color4ClampRGB(Color4& value)
{
    const auto clamp = [](Fixed component) {
        return component > fixedOne ? fixedOne : component < 0 ? 0 : component;
    };
    value.x = clamp(value.x);
    value.y = clamp(value.y);
    value.z = clamp(value.z);
    return value;
}

inline Color4& Color4NegateRGB(Color4& output, const Color4& input)
{
    output.x = SubtractFixed(fixedOne, input.x);
    output.y = SubtractFixed(fixedOne, input.y);
    output.z = SubtractFixed(fixedOne, input.z);
    return output;
}

inline Color4& Color4AdjustContrastRGB(Color4& output, const Color4& input, Fixed contrast)
{
    output.x = AddFixed(0x8000, FixedMultiply(SubtractFixed(input.x, 0x8000), contrast));
    output.y = AddFixed(0x8000, FixedMultiply(SubtractFixed(input.y, 0x8000), contrast));
    output.z = AddFixed(0x8000, FixedMultiply(SubtractFixed(input.z, 0x8000), contrast));
    return Color4ClampRGB(output);
}

inline Color4& Color4AdjustSaturationRGB(Color4& output, const Color4& input, Fixed saturation)
{
    const Fixed intensity = AddFixed(
        AddFixed(FixedMultiply(input.x, 0x3666), FixedMultiply(input.y, 0xb724)),
        FixedMultiply(input.z, 0x1275));
    output.x = AddFixed(intensity, FixedMultiply(SubtractFixed(input.x, intensity), saturation));
    output.y = AddFixed(intensity, FixedMultiply(SubtractFixed(input.y, intensity), saturation));
    output.z = AddFixed(intensity, FixedMultiply(SubtractFixed(input.z, intensity), saturation));
    return Color4ClampRGB(output);
}

inline Color4& Color4LerpRGB(Color4& output, const Color4& start, const Color4& end, Fixed fraction)
{
    output.x = AddFixed(start.x, FixedMultiply(SubtractFixed(end.x, start.x), fraction));
    output.y = AddFixed(start.y, FixedMultiply(SubtractFixed(end.y, start.y), fraction));
    output.z = AddFixed(start.z, FixedMultiply(SubtractFixed(end.z, start.z), fraction));
    return Color4ClampRGB(output);
}

inline uint16_t PackRgb565(uint32_t red, uint32_t green, uint32_t blue)
{
    return static_cast<uint16_t>(((red & 0xff) >> 3) << 11 |
                                 ((green & 0xff) >> 2) << 5 | ((blue & 0xff) >> 3));
}

inline uint32_t ExpandRgb565(uint16_t pixel)
{
    return (static_cast<uint32_t>(pixel & 0xf800) << 8) |
           (static_cast<uint32_t>(pixel & 0x07e0) << 5) |
           (static_cast<uint32_t>(pixel & 0x001f) << 3);
}

} // namespace soft3d
