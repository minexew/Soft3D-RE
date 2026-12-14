#include "soft3d/ScreenBlitter.hpp"

#include "soft3d/Dialog.hpp"

#include <algorithm>
#include <cstring>

namespace soft3d {

void S3dPoint::Set(int32_t newX, int32_t newY)
{
    x = newX;
    y = newY;
}

ScreenRect::ScreenRect(int32_t newLeft, int32_t newTop, int32_t newRight, int32_t newBottom)
{
    Set(newLeft, newTop, newRight, newBottom);
}

ScreenRect::ScreenRect(const S3dPoint& position, const S3dPoint& size)
{
    Set(position.x, position.y, AddFixed(position.x, size.x), AddFixed(position.y, size.y));
}

void ScreenRect::Zero()
{
    Set(0, 0, 0, 0);
}

void ScreenRect::Set(int32_t newLeft, int32_t newTop, int32_t newRight, int32_t newBottom)
{
    left = newLeft;
    top = newTop;
    right = newRight;
    bottom = newBottom;
}

void ScreenRect::AssignPosition(const S3dPoint& position)
{
    left = position.x;
    top = position.y;
}

void ScreenRect::AssignSdtPosition(const SdtAnimationKey& key)
{
    left = key.y;
    top = key.width;
}

void ScreenRect::Offset(int32_t x, int32_t y)
{
    left = AddFixed(left, x);
    right = AddFixed(right, x);
    top = AddFixed(top, y);
    bottom = AddFixed(bottom, y);
}

void ScreenRect::OffsetMirrored(int32_t x, int32_t y)
{
    left = AddFixed(left, x);
    right = SubtractFixed(right, x);
    top = AddFixed(top, y);
    bottom = SubtractFixed(bottom, y);
}

void ScreenRect::OffsetMirroredBoth(int32_t newLeft, int32_t newTop,
                                    int32_t newRight, int32_t newBottom)
{
    left = AddFixed(left, newLeft);
    top = AddFixed(top, newTop);
    right = SubtractFixed(right, newRight);
    bottom = SubtractFixed(bottom, newBottom);
}

void ScreenRect::OffsetReverse(int32_t x, int32_t y)
{
    left = SubtractFixed(left, x);
    right = AddFixed(right, x);
    top = SubtractFixed(top, y);
    bottom = AddFixed(bottom, y);
}

void ScreenRect::OffsetReverseBoth(int32_t newLeft, int32_t newTop,
                                   int32_t newRight, int32_t newBottom)
{
    left = SubtractFixed(left, newLeft);
    right = AddFixed(right, newRight);
    top = SubtractFixed(top, newTop);
    bottom = AddFixed(bottom, newBottom);
}

void ScreenRect::SetLeft(int32_t value)
{
    const int32_t width = GetWidth();
    left = value;
    right = AddFixed(value, width);
}

void ScreenRect::SetTop(int32_t value)
{
    const int32_t height = GetHeight();
    top = value;
    bottom = AddFixed(value, height);
}

void ScreenRect::SetPosition(int32_t x, int32_t y)
{
    const int32_t width = GetWidth();
    const int32_t height = GetHeight();
    left = x;
    right = AddFixed(x, width);
    top = y;
    bottom = AddFixed(y, height);
}

bool ScreenRect::IsEmpty() const
{
    return GetWidth() <= 0 || GetHeight() <= 0;
}

bool ScreenRect::IsZero() const
{
    return left == 0 && top == 0 && right == 0 && bottom == 0;
}

bool ScreenRect::Contains(const S3dPoint& point) const
{
    return left <= point.x && point.x <= right && top <= point.y && point.y <= bottom;
}

int32_t ScreenRect::GetWidth() const
{
    return SubtractFixed(right, left);
}

int32_t ScreenRect::GetHeight() const
{
    return SubtractFixed(bottom, top);
}

void ScreenRect::Include(const ScreenRect& other)
{
    left = std::min(left, other.left);
    right = std::max(right, other.right);
    top = std::min(top, other.top);
    bottom = std::max(bottom, other.bottom);
}

void ScreenRect::Clamp(const ScreenRect& other)
{
    left = std::max(left, other.left);
    right = std::min(right, other.right);
    top = std::max(top, other.top);
    bottom = std::min(bottom, other.bottom);
}

bool ScreenRect::operator==(const ScreenRect& other) const
{
    return left == other.left && right == other.right && top == other.top && bottom == other.bottom;
}

bool ScreenRect::operator!=(const ScreenRect& other) const
{
    return !(*this == other);
}

namespace {

constexpr uint32_t PixelHigh = 0x7fff0000;

struct BlitRegion {
    ScreenRect destination;
    ScreenRect source;
    int32_t scaleX = 0;
    int32_t scaleY = 0;
};

uint16_t PaletteColor(const Texture* source, uint8_t index)
{
    if (source->GetPalette() == nullptr ||
        (source->GetPaletteSize() != 0 && index >= source->GetPaletteSize())) {
        return 0;
    }
    uint16_t color;
    std::memcpy(&color, source->GetPalette() + static_cast<size_t>(index) * 2, 2);
    return color;
}

uint16_t AddColors(uint16_t destination, uint16_t source)
{
    const uint32_t blue = std::min<uint32_t>(0x1f, (destination & 0x1f) + (source & 0x1f));
    const uint32_t green = std::min<uint32_t>(0x7e0, (destination & 0x7e0) + (source & 0x7e0));
    const uint32_t red = std::min<uint32_t>(0xf800, (destination & 0xf800) + (source & 0xf800));
    return static_cast<uint16_t>(red | green | blue);
}

uint16_t SubtractColors(uint16_t destination, uint16_t source)
{
    const uint32_t blue = (destination & 0x1f) >= (source & 0x1f)
        ? (destination & 0x1f) - (source & 0x1f)
        : 0;
    const uint32_t green = (destination & 0x7e0) >= (source & 0x7e0)
        ? (destination & 0x7e0) - (source & 0x7e0)
        : 0;
    const uint32_t red = (destination & 0xf800) >= (source & 0xf800)
        ? (destination & 0xf800) - (source & 0xf800)
        : 0;
    return static_cast<uint16_t>(red | green | blue);
}

void ApplyMode(uint32_t& destination, uint16_t source, uint32_t mode,
               uint32_t high = PixelHigh)
{
    if (mode == 0) {
        destination = high | source;
        return;
    }
    destination |= high;
    uint16_t color = static_cast<uint16_t>(destination);
    switch (mode) {
    case 1:
        color = AddColors(color, source);
        break;
    case 2:
        color = SubtractColors(color, source);
        break;
    case 3:
        color = static_cast<uint16_t>(((color & 0xf7de) >> 1) + ((color & 0xe79c) >> 2) +
                                      ((source & 0xe79c) >> 2));
        break;
    case 4:
        color = static_cast<uint16_t>(((color & 0xf7de) >> 1) + ((source & 0xf7de) >> 1));
        break;
    case 5:
        color = static_cast<uint16_t>(((color & 0xe79c) >> 2) + ((source & 0xf7de) >> 1) +
                                      ((source & 0xe79c) >> 2));
        break;
    default:
        return;
    }
    destination = (destination & 0xffff0000) | color;
}

void ApplySecondary(uint32_t& destination, uint16_t source, uint8_t alpha)
{
    if (alpha <= 1) {
        return;
    }
    if (alpha >= 31) {
        destination = (destination & 0xffff0000) | source;
        return;
    }
    const uint16_t old = static_cast<uint16_t>(destination);
    const uint32_t destinationColor = ((old & 0xf800) << 10) | ((old & 0x7e0) << 5) | (old & 0x1f);
    const uint32_t sourceColor = ((source & 0xf800) << 10) | ((source & 0x7e0) << 5) | (source & 0x1f);
    const uint32_t interpolated = destinationColor * 32 + (sourceColor - destinationColor) * alpha;
    const uint16_t color = static_cast<uint16_t>(((interpolated & 0x7c000000) >> 15) |
        ((interpolated & 0x1f8000) >> 10) | ((interpolated & 0x3e0) >> 5));
    destination = (destination & 0xffff0000) | color;
}

bool PrepareScaled(const Texture* target, ScreenRect destination, ScreenRect source,
                   BlitRegion& region, const ScreenRect* clip = nullptr)
{
    const int32_t clipLeft = clip != nullptr ? std::max(0, clip->left) : 0;
    const int32_t clipTop = clip != nullptr ? std::max(0, clip->top) : 0;
    const int32_t destinationWidth = destination.right - destination.left;
    const int32_t destinationHeight = destination.bottom - destination.top;
    const int32_t sourceWidth = source.right - source.left;
    const int32_t sourceHeight = source.bottom - source.top;
    if (destinationWidth <= 0 || destinationHeight <= 0 || sourceWidth <= 0 || sourceHeight <= 0 ||
        destination.right <= 0 || destination.bottom <= 0) {
        return false;
    }
    region.destination = destination;
    region.source = source;
    region.scaleX = static_cast<int32_t>((static_cast<int64_t>(sourceWidth) << 16) / destinationWidth);
    region.scaleY = static_cast<int32_t>((static_cast<int64_t>(sourceHeight) << 16) / destinationHeight);
    int32_t targetWidth = static_cast<int32_t>(target->GetWidth());
    int32_t targetHeight = static_cast<int32_t>(target->GetHeight());
    if (clip != nullptr) {
        targetWidth = std::min(targetWidth, clip->right);
        targetHeight = std::min(targetHeight, clip->bottom);
    }
    if (region.destination.right > targetWidth) {
        region.source.right -= static_cast<int32_t>(
            (static_cast<int64_t>(region.destination.right - targetWidth) * region.scaleX) >> 16);
        region.destination.right = targetWidth;
    }
    if (region.destination.left >= targetWidth) {
        return false;
    }
    if (region.destination.left < clipLeft) {
        region.source.left += static_cast<int32_t>(
            (static_cast<int64_t>(clipLeft - region.destination.left) * region.scaleX) >> 16);
        region.destination.left = clipLeft;
    }
    if (region.destination.bottom > targetHeight) {
        region.source.bottom -= static_cast<int32_t>(
            (static_cast<int64_t>(region.destination.bottom - targetHeight) * region.scaleY) >> 16);
        region.destination.bottom = targetHeight;
    }
    if (region.destination.top >= targetHeight) {
        return false;
    }
    if (region.destination.top < clipTop) {
        region.source.top += static_cast<int32_t>(
            (static_cast<int64_t>(clipTop - region.destination.top) * region.scaleY) >> 16);
        region.destination.top = clipTop;
    }
    return region.destination.right > region.destination.left &&
           region.destination.bottom > region.destination.top;
}

bool PrepareUnscaled(const Texture* target, int32_t x, int32_t y, ScreenRect source,
                     BlitRegion& region)
{
    const int32_t targetWidth = static_cast<int32_t>(target->GetWidth());
    const int32_t targetHeight = static_cast<int32_t>(target->GetHeight());
    if (x >= targetWidth || y >= targetHeight) {
        return false;
    }
    if (x < 0) {
        source.left -= x;
        x = 0;
    }
    if (source.right - source.left <= 0) {
        return false;
    }
    const int32_t rightClip = x + source.right - source.left - targetWidth;
    if (rightClip > 0) {
        source.right -= rightClip;
    }
    if (y < 0) {
        source.top -= y;
        y = 0;
    }
    if (source.bottom - source.top <= 0) {
        return false;
    }
    const int32_t bottomClip = y + source.bottom - source.top - targetHeight;
    if (bottomClip > 0) {
        source.bottom -= bottomClip;
    }
    region.destination = {x, y, x + source.right - source.left, y + source.bottom - source.top};
    region.source = source;
    return region.destination.right > x && region.destination.bottom > y;
}

const Texture* ValidSecondary(const Texture* source, const Texture* secondary)
{
    if (secondary == nullptr || secondary->GetPixels() == nullptr ||
        (secondary->GetType() & 0xc0) != 0 || secondary->GetWidth() != source->GetWidth() ||
        secondary->GetHeight() != source->GetHeight()) {
        return nullptr;
    }
    return secondary;
}

int32_t ScaleFloor(int32_t value, int32_t scale)
{
    return static_cast<int32_t>((static_cast<int64_t>(value) * scale) >> 16);
}

} // namespace

UiTransform UiTransform::Fit(int32_t virtualWidth, int32_t virtualHeight,
                             int32_t targetWidth, int32_t targetHeight)
{
    UiTransform transform;
    transform.virtualWidth = virtualWidth;
    transform.virtualHeight = virtualHeight;
    transform.targetWidth = targetWidth;
    transform.targetHeight = targetHeight;
    if (virtualWidth <= 0 || virtualHeight <= 0) {
        return transform;
    }
    const int64_t scaleX = (static_cast<int64_t>(targetWidth) << 16) / virtualWidth;
    const int64_t scaleY = (static_cast<int64_t>(targetHeight) << 16) / virtualHeight;
    transform.scale = static_cast<int32_t>(std::max<int64_t>(1, std::min(scaleX, scaleY)));
    transform.offsetX = (targetWidth - ScaleFloor(virtualWidth, transform.scale)) / 2;
    transform.offsetY = (targetHeight - ScaleFloor(virtualHeight, transform.scale)) / 2;
    return transform;
}

bool UiTransform::IsIdentity() const
{
    return scale == 0x10000 && offsetX == 0 && offsetY == 0;
}

int32_t UiTransform::MapX(int32_t x) const
{
    return offsetX + ScaleFloor(x, scale);
}

int32_t UiTransform::MapY(int32_t y) const
{
    return offsetY + ScaleFloor(y, scale);
}

int32_t UiTransform::MapLeft(int32_t x) const
{
    return x <= 0 ? std::min(0, MapX(x)) : MapX(x);
}

int32_t UiTransform::MapTop(int32_t y) const
{
    return y <= 0 ? std::min(0, MapY(y)) : MapY(y);
}

int32_t UiTransform::MapRight(int32_t x) const
{
    return x >= virtualWidth ? std::max(targetWidth, MapX(x)) : MapX(x);
}

int32_t UiTransform::MapBottom(int32_t y) const
{
    return y >= virtualHeight ? std::max(targetHeight, MapY(y)) : MapY(y);
}

int32_t UiTransform::ScaleLength(int32_t length) const
{
    const int32_t scaled = ScaleFloor(length, scale);
    return length > 0 ? std::max(1, scaled) : scaled;
}

void ScreenBlitter::SetTexture(Texture* texture)
{
    target = texture;
}

Texture* ScreenBlitter::GetTexture() const
{
    return target;
}

void ScreenBlitter::SetUiTransform(const UiTransform& transform)
{
    uiTransform = transform;
}

const UiTransform& ScreenBlitter::GetUiTransform() const
{
    return uiTransform;
}

void ScreenBlitter::Clear(uint8_t red, uint8_t green, uint8_t blue)
{
    if (target == nullptr || target->GetPixels() == nullptr) {
        return;
    }
    const uint16_t color = static_cast<uint16_t>((red >> 3) << 11) |
                           static_cast<uint16_t>((green >> 2) << 5) |
                           static_cast<uint16_t>(blue >> 3);
    uint32_t* pixels = reinterpret_cast<uint32_t*>(target->GetPixels());
    const size_t count = static_cast<size_t>(target->GetWidth()) * target->GetHeight();
    for (size_t index = count - 1; index > 0; --index) {
        pixels[index] = color;
    }
}

void ScreenBlitter::FillRect(uint16_t color, ScreenRect rectangle, uint32_t mode)
{
    if (target == nullptr || target->GetPixels() == nullptr || mode > 5) return;
    if (!uiTransform.IsIdentity()) {
        rectangle = {uiTransform.MapLeft(rectangle.left), uiTransform.MapTop(rectangle.top),
                     uiTransform.MapRight(rectangle.right), uiTransform.MapBottom(rectangle.bottom)};
    }
    const int32_t left = std::max(0, rectangle.left);
    const int32_t top = std::max(0, rectangle.top);
    const int32_t right = std::min(static_cast<int32_t>(target->GetWidth()), rectangle.right);
    const int32_t bottom = std::min(static_cast<int32_t>(target->GetHeight()), rectangle.bottom);
    uint32_t* pixels = reinterpret_cast<uint32_t*>(target->GetPixels());
    for (int32_t y = top; y < bottom; ++y) {
        for (int32_t x = left; x < right; ++x) {
            ApplyMode(pixels[y * target->GetWidth() + x], color, mode, 0x6fff0000U);
        }
    }
}

void ScreenBlitter::Blit(const Texture* source, ScreenRect destination, ScreenRect sourceRect,
                         uint32_t mode, const Texture* secondary)
{
    if (uiTransform.IsIdentity()) {
        BlitScaledRaw(source, destination, sourceRect, mode, secondary, nullptr);
        return;
    }
    destination = {uiTransform.MapX(destination.left), uiTransform.MapY(destination.top),
                   uiTransform.MapX(destination.right), uiTransform.MapY(destination.bottom)};
    const ScreenRect clip = CanvasRect();
    BlitScaledRaw(source, destination, sourceRect, mode, secondary, &clip);
}

void ScreenBlitter::BlitNative(const Texture* source, ScreenRect destination,
                               ScreenRect sourceRect, uint32_t mode)
{
    BlitScaledRaw(source, destination, sourceRect, mode, nullptr, nullptr);
}

// The original screen area inside the render target; UI images are clipped to it like they were
// clipped to the phone screen.
ScreenRect ScreenBlitter::CanvasRect() const
{
    return {uiTransform.MapX(0), uiTransform.MapY(0),
            uiTransform.MapX(uiTransform.virtualWidth), uiTransform.MapY(uiTransform.virtualHeight)};
}

void ScreenBlitter::BlitScaledRaw(const Texture* source, ScreenRect destination,
                                  ScreenRect sourceRect, uint32_t mode, const Texture* secondary,
                                  const ScreenRect* clip)
{
    if (target == nullptr || source == nullptr || target->GetPixels() == nullptr ||
        source->GetPixels() == nullptr || source->GetPalette() == nullptr || mode > 5) {
        return;
    }
    BlitRegion region;
    if (!PrepareScaled(target, destination, sourceRect, region, clip)) {
        return;
    }
    secondary = ValidSecondary(source, secondary);
    uint32_t* targetPixels = reinterpret_cast<uint32_t*>(target->GetPixels());
    const int32_t targetWidth = static_cast<int32_t>(target->GetWidth());
    const int32_t sourceWidth = static_cast<int32_t>(source->GetWidth());
    const int32_t sourceHeight = static_cast<int32_t>(source->GetHeight());
    const int32_t width = region.destination.right - region.destination.left;
    const int32_t height = region.destination.bottom - region.destination.top;
    int32_t fixedY = region.source.top << 16;
    for (int32_t y = 0; y < height; ++y) {
        int32_t fixedX = 0;
        const int32_t sourceY = fixedY >> 16;
        for (int32_t x = 0; x < width; ++x) {
            const int32_t sourceXOffset = fixedX >> 16;
            const int32_t sourceX = region.source.left + sourceXOffset;
            uint32_t& pixel = targetPixels[
                static_cast<size_t>(region.destination.top + y) * targetWidth +
                region.destination.left + x];
            if (secondary != nullptr) {
                if (sourceXOffset != source->GetTransparentColor() && sourceX >= 0 &&
                    sourceX < sourceWidth && sourceY >= 0 && sourceY < sourceHeight) {
                    const size_t offset = static_cast<size_t>(sourceY) * sourceWidth + sourceX;
                    pixel |= PixelHigh;
                    ApplySecondary(pixel, PaletteColor(source, source->GetPixels()[offset]),
                                   secondary->GetPixels()[offset]);
                }
            } else if (sourceX >= 0 && sourceX < sourceWidth && sourceY >= 0 && sourceY < sourceHeight) {
                const uint8_t index = source->GetPixels()[static_cast<size_t>(sourceY) * sourceWidth + sourceX];
                if (!source->HasTransparentColor() || index != source->GetTransparentColor()) {
                    ApplyMode(pixel, PaletteColor(source, index), mode);
                }
            }
            fixedX += region.scaleX;
        }
        fixedY += region.scaleY;
    }
}

void ScreenBlitter::BlitUnscaled(const Texture* source, int32_t x, int32_t y,
                                 ScreenRect sourceRect, uint32_t mode, const Texture* secondary)
{
    if (target == nullptr || source == nullptr || target->GetPixels() == nullptr ||
        source->GetPixels() == nullptr || source->GetPalette() == nullptr || mode > 5) {
        return;
    }
    if (!uiTransform.IsIdentity()) {
        BlitUnscaledTransformed(source, x, y, sourceRect, mode, secondary);
        return;
    }
    BlitRegion region;
    if (!PrepareUnscaled(target, x, y, sourceRect, region)) {
        return;
    }
    secondary = ValidSecondary(source, secondary);
    uint32_t* targetPixels = reinterpret_cast<uint32_t*>(target->GetPixels());
    const int32_t targetWidth = static_cast<int32_t>(target->GetWidth());
    const int32_t sourceWidth = static_cast<int32_t>(source->GetWidth());
    const int32_t sourceHeight = static_cast<int32_t>(source->GetHeight());
    for (int32_t sourceY = region.source.top; sourceY < region.source.bottom; ++sourceY) {
        for (int32_t sourceX = region.source.left; sourceX < region.source.right; ++sourceX) {
            if (sourceX < 0 || sourceX >= sourceWidth || sourceY < 0 || sourceY >= sourceHeight) {
                continue;
            }
            const size_t offset = static_cast<size_t>(sourceY) * sourceWidth + sourceX;
            const int32_t destinationX = region.destination.left + sourceX - region.source.left;
            const int32_t destinationY = region.destination.top + sourceY - region.source.top;
            uint32_t& pixel = targetPixels[static_cast<size_t>(destinationY) * targetWidth + destinationX];
            if (secondary != nullptr) {
                const uint8_t alpha = secondary->GetPixels()[offset];
                if (alpha > 1) {
                    pixel |= PixelHigh;
                    ApplySecondary(pixel, PaletteColor(source, source->GetPixels()[offset]), alpha);
                }
            } else {
                const uint8_t index = source->GetPixels()[offset];
                if (!source->HasTransparentColor() || index != source->GetTransparentColor()) {
                    ApplyMode(pixel, PaletteColor(source, index), mode);
                }
            }
        }
    }
}

// Same per-pixel semantics as the unscaled path, but every source pixel covers a scaled block of
// the render target (nearest-neighbor).
void ScreenBlitter::BlitUnscaledTransformed(const Texture* source, int32_t x, int32_t y,
                                            ScreenRect sourceRect, uint32_t mode,
                                            const Texture* secondary)
{
    const int32_t width = sourceRect.right - sourceRect.left;
    const int32_t height = sourceRect.bottom - sourceRect.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    const int32_t left = uiTransform.MapX(x);
    const int32_t top = uiTransform.MapY(y);
    const int32_t right = uiTransform.MapX(x + width);
    const int32_t bottom = uiTransform.MapY(y + height);
    const int32_t destinationWidth = right - left;
    const int32_t destinationHeight = bottom - top;
    if (destinationWidth <= 0 || destinationHeight <= 0) {
        return;
    }
    const int32_t targetWidth = static_cast<int32_t>(target->GetWidth());
    const int32_t targetHeight = static_cast<int32_t>(target->GetHeight());
    const ScreenRect canvas = CanvasRect();
    const int32_t startX = std::max({0, left, canvas.left});
    const int32_t endX = std::min({targetWidth, right, canvas.right});
    const int32_t startY = std::max({0, top, canvas.top});
    const int32_t endY = std::min({targetHeight, bottom, canvas.bottom});
    secondary = ValidSecondary(source, secondary);
    uint32_t* targetPixels = reinterpret_cast<uint32_t*>(target->GetPixels());
    const int32_t sourceWidth = static_cast<int32_t>(source->GetWidth());
    const int32_t sourceHeight = static_cast<int32_t>(source->GetHeight());
    for (int32_t destinationY = startY; destinationY < endY; ++destinationY) {
        const int32_t sourceY = sourceRect.top + static_cast<int32_t>(
            static_cast<int64_t>(destinationY - top) * height / destinationHeight);
        if (sourceY < 0 || sourceY >= sourceHeight) {
            continue;
        }
        uint32_t* row = targetPixels + static_cast<size_t>(destinationY) * targetWidth;
        for (int32_t destinationX = startX; destinationX < endX; ++destinationX) {
            const int32_t sourceX = sourceRect.left + static_cast<int32_t>(
                static_cast<int64_t>(destinationX - left) * width / destinationWidth);
            if (sourceX < 0 || sourceX >= sourceWidth) {
                continue;
            }
            const size_t offset = static_cast<size_t>(sourceY) * sourceWidth + sourceX;
            uint32_t& pixel = row[destinationX];
            if (secondary != nullptr) {
                const uint8_t alpha = secondary->GetPixels()[offset];
                if (alpha > 1) {
                    pixel |= PixelHigh;
                    ApplySecondary(pixel, PaletteColor(source, source->GetPixels()[offset]), alpha);
                }
            } else {
                const uint8_t index = source->GetPixels()[offset];
                if (!source->HasTransparentColor() || index != source->GetTransparentColor()) {
                    ApplyMode(pixel, PaletteColor(source, index), mode);
                }
            }
        }
    }
}

} // namespace soft3d
