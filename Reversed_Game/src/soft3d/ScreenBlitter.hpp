#pragma once

#include "soft3d/Fixed.hpp"
#include "soft3d/Texture.hpp"

#include <cstdint>

namespace soft3d {

struct SdtAnimationKey;

struct S3dPoint {
    int32_t x = 0;
    int32_t y = 0;

    void Set(int32_t x, int32_t y);
};

struct ScreenRect {
    int32_t left = 0;
    int32_t top = 0;
    int32_t right = 0;
    int32_t bottom = 0;

    ScreenRect() = default;
    ScreenRect(int32_t left, int32_t top, int32_t right, int32_t bottom);
    ScreenRect(const S3dPoint& position, const S3dPoint& size);

    void Zero();
    void Set(int32_t left, int32_t top, int32_t right, int32_t bottom);
    void AssignPosition(const S3dPoint& position);
    void AssignSdtPosition(const SdtAnimationKey& key);
    void Offset(int32_t x, int32_t y);
    void OffsetMirrored(int32_t x, int32_t y);
    void OffsetMirroredBoth(int32_t left, int32_t top, int32_t right, int32_t bottom);
    void OffsetReverse(int32_t x, int32_t y);
    void OffsetReverseBoth(int32_t left, int32_t top, int32_t right, int32_t bottom);
    void SetLeft(int32_t left);
    void SetTop(int32_t top);
    void SetPosition(int32_t x, int32_t y);
    bool IsEmpty() const;
    bool IsZero() const;
    bool Contains(const S3dPoint& point) const;
    int32_t GetWidth() const;
    int32_t GetHeight() const;
    void Include(const ScreenRect& other);
    void Clamp(const ScreenRect& other);

    bool operator==(const ScreenRect& other) const;
    bool operator!=(const ScreenRect& other) const;
};

// PC extension: maps the original 2D UI coordinate space (virtual canvas, normally 320x240)
// onto a larger render target. The canvas is scaled uniformly and centered; the identity
// transform reproduces the original behavior exactly.
struct UiTransform {
    int32_t virtualWidth = 320;
    int32_t virtualHeight = 240;
    int32_t targetWidth = 320;
    int32_t targetHeight = 240;
    int32_t offsetX = 0;
    int32_t offsetY = 0;
    int32_t scale = 0x10000;   // 16.16 fixed point

    static UiTransform Fit(int32_t virtualWidth, int32_t virtualHeight,
                           int32_t targetWidth, int32_t targetHeight);
    bool IsIdentity() const;
    int32_t MapX(int32_t x) const;
    int32_t MapY(int32_t y) const;
    // Edge-extending mapping: canvas edges snap to the target edges so full-width bars and
    // backgrounds cover the whole widescreen frame.
    int32_t MapLeft(int32_t x) const;
    int32_t MapTop(int32_t y) const;
    int32_t MapRight(int32_t x) const;
    int32_t MapBottom(int32_t y) const;
    int32_t ScaleLength(int32_t length) const;
};

class ScreenBlitter {
public:
    void SetTexture(Texture* texture);
    Texture* GetTexture() const;
    void SetUiTransform(const UiTransform& transform);
    const UiTransform& GetUiTransform() const;
    void Clear(uint8_t red, uint8_t green, uint8_t blue);
    void FillRect(uint16_t color, ScreenRect rectangle, uint32_t mode = 0);
    void Blit(const Texture* source, ScreenRect destination, ScreenRect sourceRect,
              uint32_t mode = 0, const Texture* secondary = nullptr);
    void BlitUnscaled(const Texture* source, int32_t x, int32_t y, ScreenRect sourceRect,
                      uint32_t mode = 0, const Texture* secondary = nullptr);
    // Draws in render-target pixels, bypassing the UI transform (for 3D screen effects).
    void BlitNative(const Texture* source, ScreenRect destination, ScreenRect sourceRect,
                    uint32_t mode = 0);

private:
    void BlitScaledRaw(const Texture* source, ScreenRect destination, ScreenRect sourceRect,
                       uint32_t mode, const Texture* secondary, const ScreenRect* clip);
    ScreenRect CanvasRect() const;
    void BlitUnscaledTransformed(const Texture* source, int32_t x, int32_t y,
                                 ScreenRect sourceRect, uint32_t mode, const Texture* secondary);

    Texture* target = nullptr;
    UiTransform uiTransform;
};

} // namespace soft3d
