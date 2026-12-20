#include "soft3d/Effects.hpp"
#include "soft3d/Camera.hpp"
#include "soft3d/Object.hpp"
#include "soft3d/s3dResManager.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <iostream>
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

void Append32(std::vector<uint8_t>& bytes, uint32_t value)
{
    const std::size_t offset = bytes.size();
    bytes.resize(offset + 4);
    std::memcpy(bytes.data() + offset, &value, 4);
}

std::unique_ptr<soft3d::Texture> MakeWhiteTexture()
{
    auto texture = std::make_unique<soft3d::Texture>();
    std::vector<uint8_t> bytes;
    Append32(bytes, 2U | (0x50U << 8) | (0xffffU << 16));
    Append32(bytes, 2);
    Append32(bytes, 2);
    for (uint32_t index = 0; index < 64; ++index) {
        const uint16_t color = 0xffff;
        const std::size_t offset = bytes.size();
        bytes.resize(offset + 2);
        std::memcpy(bytes.data() + offset, &color, 2);
    }
    bytes.insert(bytes.end(), {0, 0, 0, 0});
    CHECK(texture->ParseStx(bytes.data()) == soft3d::S3D_OK);
    return texture;
}

std::unique_ptr<soft3d::Texture> MakeAlphaTexture()
{
    auto texture = std::make_unique<soft3d::Texture>();
    std::vector<uint8_t> bytes;
    Append32(bytes, (0x10U << 8) | (0xffffU << 16));
    Append32(bytes, 2);
    Append32(bytes, 2);
    bytes.insert(bytes.end(), {31, 31, 31, 31});
    CHECK(texture->ParseStx(bytes.data()) == soft3d::S3D_OK);
    return texture;
}

soft3d::Matrix4 DepthProjection()
{
    soft3d::Matrix4 projection = soft3d::Matrix4::Identity();
    projection.values[11] = soft3d::fixedOne;
    projection.values[15] = 0;
    return projection;
}

uint32_t Pixel(soft3d::Renderer& renderer, int32_t x, int32_t y)
{
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    return pixels[y * renderer.GetWidth() + x];
}

void TestFixedMath()
{
    CHECK(soft3d::FixedSin(0) == 0);
    CHECK(soft3d::FixedSin(0x400) == 46340);
#ifdef SOFT3D_TRIG_USE_MATH
    CHECK(soft3d::FixedSin(0x800) == 65536);
    CHECK(soft3d::FixedCos(0) == 65536);
#else
    CHECK(soft3d::FixedSin(0x800) == 65535);
    CHECK(soft3d::FixedCos(0) == 65535);
    CHECK(soft3d::FixedTan(0x7ff) == 85450510);
#endif
    CHECK(soft3d::FixedTan(0) == 0);
    CHECK(soft3d::FixedTan(0x400) == 65536);
    CHECK(soft3d::FixedTan(0x800) == static_cast<soft3d::Fixed>(0x80000001U));
    CHECK(soft3d::FixedTan(0xc00) == -65536);
    CHECK(soft3d::FixedArcTangent(soft3d::fixedOne) == 0x41d);
    const soft3d::Vec3 rotated = soft3d::RotateY({soft3d::fixedOne, 0, 0}, 0x800);
#ifdef SOFT3D_TRIG_USE_MATH
    CHECK(rotated.x == 0 && rotated.y == 0 && rotated.z == -65536);
#else
    CHECK(rotated.x == 0 && rotated.y == 0 && rotated.z == -65535);
#endif
    soft3d::Matrix4 model = soft3d::Matrix4::Identity();
    model.values[0] = 0;
    model.values[1] = -soft3d::fixedOne;
    model.values[4] = soft3d::fixedOne;
    model.values[5] = 0;
    soft3d::Matrix4 view = soft3d::Matrix4::Identity();
    view.values[12] = 5 * soft3d::fixedOne;
    view.values[13] = 6 * soft3d::fixedOne;
    view.values[14] = 7 * soft3d::fixedOne;
    const soft3d::Vec3 point{soft3d::fixedOne, 2 * soft3d::fixedOne, 3 * soft3d::fixedOne};
    const soft3d::Vec3 combined = soft3d::Transform(soft3d::Multiply(model, view), point);
    const soft3d::Vec3 sequential = soft3d::Transform(view, soft3d::Transform(model, point));
    CHECK(combined.x == sequential.x && combined.y == sequential.y && combined.z == sequential.z);

    soft3d::Renderer renderer(8, 8);
    soft3d::Camera camera(8, 8, &renderer);
    camera.SetLookAt({0, 0, 0}, {soft3d::fixedOne, 0, 0}, {0, soft3d::fixedOne, 0});
    CHECK(camera.GetRollMatrix().values[0] == 0);
#ifdef SOFT3D_TRIG_USE_MATH
    CHECK(camera.GetRollMatrix().values[8] == 65536);
#else
    CHECK(camera.GetRollMatrix().values[8] == 65535);
#endif
}

void TestTextureResize()
{
    auto texture = MakeWhiteTexture();
    CHECK(texture->GetPalette() != nullptr);
    CHECK(texture->GetType() == 0x50);
    CHECK(texture->GetPixelSize() == 4);
    CHECK(texture->Resize(2, 2, 2) == soft3d::S3D_OK);
    CHECK(texture->GetType() == 0x50);
    CHECK(texture->GetPalette() == nullptr);
    CHECK(texture->GetPixelSize() == 16);
    CHECK(texture->GetPixels() != nullptr);
}

void TestStxPaletteAlignment()
{
    std::vector<uint8_t> bytes;
    Append32(bytes, 3U | (0x91U << 8) | (2U << 16));
    Append32(bytes, 2);
    Append32(bytes, 1);
    const std::array<uint8_t, 6> palette = {10, 11, 12, 13, 14, 15};
    bytes.insert(bytes.end(), palette.begin(), palette.end());
    bytes.insert(bytes.end(), {0xaa, 0xbb});
    bytes.insert(bytes.end(), {1, 2});
    soft3d::Texture texture;
    CHECK(texture.ParseStx(bytes.data()) == soft3d::S3D_OK);
    CHECK(texture.GetType() == 0x91 && texture.GetPaletteSize() == 3);
    CHECK(texture.GetPixelSize() == 2 && texture.GetPalette() != nullptr);
    CHECK(std::equal(palette.begin(), palette.end(), texture.GetPalette()));
    CHECK(texture.GetPixels()[0] == 1 && texture.GetPixels()[1] == 2);
    CHECK(texture.HasTransparentColor() && texture.GetTransparentColor() == 2);
}

void TestStxPixelDepths()
{
    for (const uint32_t type : {0x00U, 0x10U, 0x20U, 0x30U}) {
        const uint32_t bytesPerPixel = (type & 0x30U) >> 4;
        const uint32_t expectedBytes = bytesPerPixel == 0 ? 4 : bytesPerPixel;
        std::vector<uint8_t> bytes;
        Append32(bytes, 0xffff0000U | (type << 8));
        Append32(bytes, 2);
        Append32(bytes, 1);
        for (uint32_t index = 0; index < 2 * expectedBytes; ++index) {
            bytes.push_back(static_cast<uint8_t>(index + 1));
        }
        soft3d::Texture texture;
        CHECK(texture.ParseStx(bytes.data()) == soft3d::S3D_OK);
        CHECK(texture.GetType() == type && texture.GetPixelSize() == 2 * expectedBytes);
        CHECK(texture.GetFixedWidth() == 0x20000 && texture.GetFixedHeight() == 0x10000);
        CHECK(texture.GetWidthLog2() == 1 && texture.GetPalette() == nullptr);
        CHECK(!texture.HasTransparentColor());
        for (uint32_t index = 0; index < 2 * expectedBytes; ++index) {
            CHECK(texture.GetPixels()[index] == index + 1);
        }
    }

    std::vector<uint8_t> palette64;
    Append32(palette64, 1U | (0x60U << 8) | (0xffffU << 16));
    Append32(palette64, 1);
    Append32(palette64, 1);
    for (uint32_t index = 0; index < 64; ++index) palette64.push_back(static_cast<uint8_t>(index));
    palette64.insert(palette64.end(), {0xaa, 0xbb});
    soft3d::Texture twoByteIndexed;
    CHECK(twoByteIndexed.ParseStx(palette64.data()) == soft3d::S3D_OK);
    CHECK(twoByteIndexed.GetPaletteSize() == 1 && twoByteIndexed.GetPixelSize() == 2);
    CHECK(twoByteIndexed.GetPixels()[0] == 0xaa && twoByteIndexed.GetPixels()[1] == 0xbb);

    std::vector<uint8_t> implicitPalette;
    Append32(implicitPalette, 0x80U << 8);
    Append32(implicitPalette, 1);
    Append32(implicitPalette, 1);
    implicitPalette.resize(12 + 512, 0x5a);
    implicitPalette.insert(implicitPalette.end(), {1, 2, 3, 4});
    soft3d::Texture fourByteIndexed;
    CHECK(fourByteIndexed.ParseStx(implicitPalette.data()) == soft3d::S3D_OK);
    CHECK(fourByteIndexed.GetPaletteSize() == 256 && fourByteIndexed.GetPixelSize() == 4);
    CHECK(fourByteIndexed.GetPixels()[0] == 1 && fourByteIndexed.GetPixels()[3] == 4);
}

void TestLensflare()
{
    soft3d::Renderer renderer(16, 16);
    soft3d::Camera camera(16, 16, &renderer);
    soft3d::ScreenBlitter blitter;
    soft3d::Lensflare flare(&renderer, &blitter);
    auto texture = MakeWhiteTexture();
    flare.SetSource({0, 0, 0x40000});
    flare.SetElement(0, texture.get(), 0);
    flare.SetElement(5, texture.get(), 0);
    CHECK(flare.IsElementEnabled(0));
    CHECK(!flare.IsElementEnabled(5));

    renderer.Clear(0x1111);
    flare.Render();
    CHECK(Pixel(renderer, 6, 6) == 0x7fffffff);
    CHECK(Pixel(renderer, 7, 7) == 0x7fffffff);
    CHECK(Pixel(renderer, 5, 5) == 0x1111);

    renderer.Clear(0x1111);
    uint32_t* pixels = reinterpret_cast<uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    pixels[7 * 16 + 7] = 0xffff1111;
    flare.Render();
    CHECK(Pixel(renderer, 7, 7) == 0xffff1111);
    flare.ClearElements();
    flare.Render();
    CHECK(Pixel(renderer, 8, 8) == 0x1111);
}

void TestBillboardGroup()
{
    soft3d::Renderer renderer(16, 16);
    soft3d::Camera camera(16, 16, &renderer);
    soft3d::BillboardGroup group(&renderer, &camera, 1);
    auto texture = MakeWhiteTexture();
    group.SetTexture(texture.get());
    CHECK(group.AddBillboard({soft3d::fixedOne, soft3d::fixedOne, {0, 0, 0x40000}}));
    CHECK(!group.AddBillboard({soft3d::fixedOne, soft3d::fixedOne, {0, 0, 0x40000}}));
    renderer.Clear(0x1111);
    group.Render();
    CHECK(Pixel(renderer, 8, 7) == 0x4000ffff);
    CHECK(Pixel(renderer, 0, 0) == 0x1111);

    group.ClearBillboards();
    CHECK(group.GetBillboardCount() == 0);
    CHECK(!group.AddBillboard({soft3d::fixedOne, soft3d::fixedOne, {0, 0, -0x40000}}));
    soft3d::BillboardGroup behind(&renderer, &camera, 1);
    behind.SetTexture(texture.get());
    CHECK(behind.AddBillboard({soft3d::fixedOne, soft3d::fixedOne, {0, 0, -0x40000}}));
    renderer.Clear(0x1111);
    behind.Render();
    CHECK(Pixel(renderer, 8, 8) == 0x1111);
}

void TestFakeShadow()
{
    soft3d::Renderer renderer(16, 16);
    renderer.SetProjectionMatrix(DepthProjection());
    soft3d::FakeShadow shadow(&renderer);
    shadow.Initialize(soft3d::fixedOne);
    CHECK(shadow.GetVertices().vertexCount == 12);
    CHECK(shadow.GetVertices().dataByteSize == 144);
    shadow.ScaleXZ(0x8000);
    soft3d::Matrix4 transform = soft3d::Matrix4::Identity();
    transform.values[6] = -soft3d::fixedOne;
    transform.values[9] = soft3d::fixedOne;
    transform.values[14] = 0x40000;
    shadow.SetTransform(transform);
    renderer.Clear(0xffff);
    shadow.Render();
    CHECK(Pixel(renderer, 8, 8) == 0x00000000);
    CHECK(Pixel(renderer, 0, 0) == 0xffff);
    const uint32_t before = Pixel(renderer, 8, 8);
    shadow.SetColor(255, 0, 0);
    shadow.Render();
    CHECK(Pixel(renderer, 8, 8) == 0x0000f800);
    CHECK(Pixel(renderer, 8, 8) != before);
}

void TestGunFire()
{
    soft3d::Renderer renderer(16, 16);
    soft3d::Camera camera(16, 16, &renderer);
    soft3d::GunFire fire(&renderer, &camera);
    auto texture = MakeWhiteTexture();
    auto alpha = MakeAlphaTexture();
    fire.SetTextures(texture.get(), alpha.get());
    fire.Trigger({0, 0, 0x40000}, 2);
    CHECK(fire.GetVertices().vertexCount == 4);
    renderer.Clear(0x1111);
    fire.Render();
    CHECK(fire.GetFramesRemaining() == 1);
    CHECK(Pixel(renderer, 8, 7) == 0x4000ffff);
    fire.Render();
    CHECK(fire.GetFramesRemaining() == 0);
    renderer.Clear(0x1111);
    fire.Render();
    CHECK(Pixel(renderer, 8, 8) == 0x1111);
}

soft3d::Animation MakeAnimation()
{
    soft3d::Animation animation;
    std::vector<uint8_t> bytes(16 + 4 + 36, 0);
    const uint32_t start = 0;
    const uint32_t end = 100;
    const uint32_t tracks = 1;
    const uint32_t keys = 1;
    std::memcpy(bytes.data(), &start, 4);
    std::memcpy(bytes.data() + 4, &end, 4);
    std::memcpy(bytes.data() + 12, &tracks, 2);
    std::memcpy(bytes.data() + 16, &keys, 4);
    for (unsigned index = 0; index < 9; ++index) {
        const uint16_t magnitude = index == 0 || index == 4 || index == 8 ? 0xffff : 0;
        std::memcpy(bytes.data() + 26 + index * 2, &magnitude, 2);
    }
    CHECK(animation.ParseSai(bytes.data()) == soft3d::S3D_OK);
    return animation;
}

void TestObjectApi()
{
    soft3d::ObjectRes model;
    soft3d::Animation animation = MakeAnimation();
    soft3d::Renderer renderer(16, 16);
    soft3d::Object object(&renderer);
    object.SetModel(&model);
    object.SetAnimation(&animation);
    CHECK(object.GetAnimationTime() == 0);
    CHECK(object.GetAnimationSpeed() == 300);
    CHECK(object.GetMatrixPalette().size() == 1);
    object.SetAnimationPaused(true);
    CHECK(!object.AdvanceAnimation());
    CHECK(object.GetAnimationTime() == 0);
    object.SetAnimationPaused(false);
    CHECK(object.AdvanceAnimation());
    CHECK(object.GetAnimationTime() == 200);
    object.SetAnimationPlayback(-1, false);
    CHECK(object.GetAnimationTime() == 100);
    CHECK(object.AdvanceAnimation());
    CHECK(object.GetAnimationTime() == 0);

    soft3d::Matrix4 view = soft3d::Matrix4::Identity();
    view.values[14] = 0x40000;
    renderer.SetProjectionMatrix(soft3d::Matrix4::Identity());
    renderer.SetViewMatrix(view);
    object.SetAnimationTime(0);
    object.RenderNormal();
    CHECK(object.GetMatrixPalette()[0].values[14] == 0x40000);
    object.SetPosition({0x20000, 0x30000, 0x40000});
    object.SetAxisX({0, soft3d::fixedOne, 0});
    object.SetAxisY({-soft3d::fixedOne, 0, 0});
    object.UpdateTransform();
    CHECK(object.GetModelMatrix().values[1] == soft3d::fixedOne);
    CHECK(object.GetModelMatrix().values[4] == -soft3d::fixedOne);
    const soft3d::Vec3 transformed = soft3d::Transform(
        object.GetModelMatrix(), {soft3d::fixedOne, 0, 0});
    CHECK(transformed.x == 0x20000 && transformed.y == 0x40000 && transformed.z == 0x40000);
    soft3d::Matrix4 accumulated = soft3d::Matrix4::Identity();
    accumulated.values[0] = 0xb6;
    accumulated.values[1] = 0xb6;
    accumulated.values[4] = 0xb6;
    soft3d::Matrix4 coefficients;
    coefficients.values[0] = 0xb6;
    coefficients.values[4] = 0xb6;
    CHECK(soft3d::Multiply(accumulated, coefficients).values[0] == 1);
    CHECK(soft3d::Transform(accumulated, {0xb6, 0xb6, 0}).x == 1);
    object.RenderNormal();
    const soft3d::Matrix4 sampled = animation.SampleTransform(0, 0);
    const soft3d::Matrix4 expected = soft3d::Multiply(sampled,
        soft3d::Multiply(object.GetModelMatrix(), view));
    CHECK(object.GetMatrixPalette()[0].values == expected.values);
    object.SetBoneTransform(0, soft3d::Matrix4::Identity());
    object.SetAnimationTime(5);
    object.SetAnimationPaused(true);
    object.SetAnimation(nullptr);
    CHECK(object.GetAnimation() == nullptr);
    CHECK(object.GetAnimationTime() == 0);
    CHECK(object.IsAnimationPaused());
    CHECK(object.GetMatrixPalette().empty());
    CHECK(object.GetSurface(0) == nullptr);
    CHECK(object.GetVertexCount() == 0);
    CHECK(object.GetTriangleCount() == 0);
    CHECK(!object.HasTransparency());
}

void TestMatrixPaletteIndex()
{
    soft3d::Renderer renderer(16, 16);
    renderer.SetProjectionMatrix(DepthProjection());
    renderer.Clear(0);
    renderer.SetCullMode(0);
    renderer.SetDepthTestEnabled(false);
    renderer.SetFlatColor(0xf800);
    soft3d::SojVertices vertices;
    vertices.format = 0x11;
    vertices.strideBytes = 16;
    vertices.vertexCount = 3;
    vertices.dataByteSize = 48;
    const soft3d::Vec3 positions[] = {{0, 0, 0x30000}, {0x10000, 0, 0x30000},
                                      {0, 0x10000, 0x30000}};
    for (const soft3d::Vec3& position : positions) {
        Append32(vertices.data, 1);
        Append32(vertices.data, static_cast<uint32_t>(position.x));
        Append32(vertices.data, static_cast<uint32_t>(position.y));
        Append32(vertices.data, static_cast<uint32_t>(position.z));
    }
    soft3d::SojIndices indices;
    indices.data = {0, 0, 1, 0, 2, 0};
    soft3d::Matrix4 offscreen = soft3d::Matrix4::Identity();
    offscreen.values[12] = -0x40000;
    const std::vector<soft3d::Matrix4> palette = {offscreen, DepthProjection()};
    soft3d::SojSurface surface;
    surface.vertices = vertices;
    surface.indices = indices;
    surface.primitiveType = 4;
    surface.primitiveCount = 1;
    renderer.DrawIndexedSurface(surface, nullptr, nullptr, nullptr, palette);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 16 * 16,
                      [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
    soft3d::Matrix4 perspective = soft3d::Matrix4::Identity();
    perspective.values[10] = 0;
    perspective.values[11] = soft3d::fixedOne;
    perspective.values[15] = 0;
    renderer.Clear(0);
    renderer.DrawIndexedSurface(surface, nullptr, nullptr, nullptr, {offscreen, perspective});
    CHECK(std::any_of(pixels, pixels + 16 * 16,
                      [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
}

void TestProjectionAccumulationOrder()
{
    soft3d::Matrix4 projection{};
    projection.values[0] = 0x12345;
    projection.values[4] = 0x23456;
    projection.values[8] = 0x34567;
    projection.values[15] = soft3d::fixedOne;
    soft3d::Renderer renderer(8, 8);
    renderer.SetProjectionMatrix(soft3d::Matrix4::Identity());
    renderer.SetViewMatrix(projection);
    soft3d::Vec3 projected;
    CHECK(renderer.ProjectPoint({0x1111, 0x2222, 0x3333}, projected));
    CHECK(projected.x == 0x79888 && projected.y == 0x38000 && projected.z == 0x10000);

    std::vector<uint8_t> bytes;
    for (uint32_t value : {0U, 0U, 0U, 0U, 0x1111U, 0x2222U, 0x3333U,
                           0x1111U, 0x2222U, 0x3333U}) {
        Append32(bytes, value);
    }
    soft3d::ObjectRes model;
    CHECK(model.ParseSoj(bytes.data()) == soft3d::S3D_OK);
    soft3d::Object object(&renderer);
    object.SetModel(&model);
    soft3d::Matrix4 view{};
    view.values[2] = 0x12345;
    view.values[6] = 0x23456;
    view.values[10] = 0x34567;
    view.values[14] = 0x789a;
    renderer.SetViewMatrix(view);
    CHECK(object.GetCameraDepth() == 0x17ebc);
}

void TestFarClipOwnership()
{
    soft3d::SojVertices vertices;
    vertices.format = 1;
    vertices.strideBytes = 12;
    vertices.vertexCount = 3;
    vertices.dataByteSize = 36;
    const soft3d::Fixed depth = 0x960000;
    const soft3d::Vec3 positions[] = {{-depth, -depth, depth}, {depth, -depth, depth},
                                      {-depth, depth, depth}};
    for (const soft3d::Vec3& position : positions) {
        Append32(vertices.data, static_cast<uint32_t>(position.x));
        Append32(vertices.data, static_cast<uint32_t>(position.y));
        Append32(vertices.data, static_cast<uint32_t>(position.z));
    }
    soft3d::SojIndices indices;
    indices.data = {0, 0, 1, 0, 2, 0};

    soft3d::Renderer renderer(16, 16);
    renderer.SetProjectionMatrix(DepthProjection());
    renderer.SetCullMode(0);
    renderer.SetDepthTestEnabled(false);
    renderer.SetFlatColor(0xf800);
    renderer.Clear(0);
    renderer.DrawSequential(vertices, 4, 0, 1);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 16 * 16,
                      [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));

    const soft3d::SojVertices secondary = vertices;
    renderer.Clear(0);
    renderer.DrawIndexedTextured(vertices, secondary, indices, 4, 0, 1);
    CHECK(std::none_of(pixels, pixels + 16 * 16,
                       [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
}

void TestSecondaryMatrixPaletteIndex()
{
    const soft3d::Vec3 positions[] = {{0, 0, 0x30000}, {0x10000, 0, 0x30000},
                                      {0, 0x10000, 0x30000}};
    soft3d::SojVertices primary;
    primary.format = 0x11;
    primary.strideBytes = 16;
    primary.vertexCount = 3;
    primary.dataByteSize = 48;
    soft3d::SojVertices secondary;
    secondary.format = 1;
    secondary.strideBytes = 12;
    secondary.vertexCount = 3;
    secondary.dataByteSize = 36;
    for (const soft3d::Vec3& position : positions) {
        Append32(primary.data, 0x10000);
        Append32(primary.data, static_cast<uint32_t>(position.x));
        Append32(primary.data, static_cast<uint32_t>(position.y));
        Append32(primary.data, static_cast<uint32_t>(position.z));
        Append32(secondary.data, static_cast<uint32_t>(position.x));
        Append32(secondary.data, static_cast<uint32_t>(position.y));
        Append32(secondary.data, static_cast<uint32_t>(position.z));
    }
    soft3d::SojIndices indices;
    indices.data = {0, 0, 1, 0, 2, 0};
    soft3d::Matrix4 offscreen = soft3d::Matrix4::Identity();
    offscreen.values[12] = -0x40000;
    const std::vector<soft3d::Matrix4> palette = {offscreen, DepthProjection()};

    soft3d::Renderer renderer(16, 16);
    renderer.SetProjectionMatrix(DepthProjection());
    renderer.SetCullMode(0);
    renderer.SetDepthTestEnabled(false);
    renderer.SetFlatColor(0xf800);
    renderer.SetModelMatrix(offscreen);
    renderer.Clear(0);
    renderer.DrawIndexedTextured(primary, secondary, indices, 4, 0, 1, 0, palette);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 16 * 16,
                      [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));

    for (uint32_t index = 0; index < 3; ++index) {
        const uint32_t invalid = 0x20000;
        std::memcpy(primary.data.data() + index * 16, &invalid, 4);
    }
    renderer.SetModelMatrix(soft3d::Matrix4::Identity());
    renderer.Clear(0);
    renderer.DrawIndexedTextured(primary, secondary, indices, 4, 0, 1, 0, palette);
    CHECK(std::none_of(pixels, pixels + 16 * 16,
                       [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
}

void TestRealLamp()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager manager;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::Renderer renderer(64, 64);
    soft3d::Camera camera(64, 64, &renderer);
    soft3d::Object object(&renderer);
    CHECK(object.Load(&manager, u"oszp_diaodeng_a", 0) == soft3d::S3D_OK);
    CHECK(object.LoadMaterials(0) == soft3d::S3D_OK);
    auto* animation = dynamic_cast<soft3d::Animation*>(manager.GetResource(
        soft3d::ResourceAnimation, 0, u"oszp_diaodeng_a"));
    CHECK(animation != nullptr);
    CHECK(animation->GetTrackCount() == 5);
    CHECK(object.GetModel()->GetObjects().size() == 3);
    for (const soft3d::SojObject& material : object.GetModel()->GetObjects()) {
        CHECK(material.cullMode == 2);
    }
    CHECK(object.GetModel()->GetSurfaces().size() == 5);
    CHECK(object.GetSurface(0)->primitiveCount == 12);
    CHECK(object.GetSurface(1)->primitiveCount == 4);
    CHECK(object.GetSurface(2)->primitiveCount == 4);
    CHECK(object.GetSurface(3)->primitiveCount == 2);
    CHECK(object.GetSurface(4)->primitiveCount == 2);
    object.SetAnimation(animation);
    object.SetPosition({0, 0, 0x80000});
    object.UpdateTransform();
    renderer.Clear(0x1111);
    object.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 64 * 64,
                      [](uint32_t pixel) { return (pixel & 0xffff) != 0x1111; }));
    const std::vector<uint32_t> firstFrame(pixels, pixels + 64 * 64);
    const auto hash = [&pixels] {
        uint32_t value = 2166136261U;
        for (std::size_t index = 0; index < 64 * 64; ++index) {
            value = (value ^ pixels[index]) * 16777619U;
        }
        return value;
    };
    const uint32_t firstHash = hash();
    object.SetAnimationTime(1200);
    renderer.Clear(0x1111);
    object.Render();
    CHECK(!std::equal(firstFrame.begin(), firstFrame.end(), pixels));
    const uint32_t secondHash = hash();
    CHECK(firstHash == 0xc6cfa92b);
    CHECK(secondHash == 0xe82e7658);
#endif
}

void TestRealObject()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager manager;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::Renderer renderer(64, 64);
    soft3d::Camera camera(64, 64, &renderer);
    soft3d::Object object(&renderer);
    CHECK(object.Load(&manager, u"cg_bully_tuomao_a", 0) == soft3d::S3D_OK);
    CHECK(object.LoadMaterials(0) == soft3d::S3D_OK);
    CHECK(object.GetSurface(0) != nullptr);
    CHECK(object.GetVertexCount() != 0);
    CHECK(object.GetTriangleCount() != 0);
    CHECK(object.GetPrimaryBounds().minimum.x == object.GetModel()->GetTrailer()[0]);
    CHECK(object.GetPrimaryBounds().maximum.z == object.GetModel()->GetTrailer()[5]);

    auto* animation = dynamic_cast<soft3d::Animation*>(manager.GetResource(
        soft3d::ResourceAnimation, 0, u"cg_bully_cc_aa"));
    CHECK(animation != nullptr);
    object.SetAnimation(animation);
    object.SetPosition({0, 0, 0x100000});
    object.UpdateTransform();
    renderer.Clear(0x1111);
    object.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 64 * 64,
                      [](uint32_t pixel) { return pixel != 0x1111; }));
    const std::vector<uint32_t> normalFrame(pixels, pixels + 64 * 64);
    std::vector<std::vector<uint32_t>> fadeFrames;
    for (const uint32_t blendMode : {3U, 2U, 1U}) {
        for (std::size_t index = 0; index < object.GetModel()->GetObjects().size(); ++index) {
            object.SetMaterialBlendMode(static_cast<uint32_t>(index), blendMode);
        }
        renderer.Clear(0x1111);
        object.Render();
        fadeFrames.emplace_back(pixels, pixels + 64 * 64);
        CHECK(!std::equal(normalFrame.begin(), normalFrame.end(), pixels));
    }
    CHECK(fadeFrames[0] != fadeFrames[1] && fadeFrames[1] != fadeFrames[2] &&
          fadeFrames[0] != fadeFrames[2]);
    CHECK(!renderer.GetRaster().IsDepthWriteEnabled());
    object.SetRenderMode(soft3d::ObjectRenderMode::SecondaryStreams);
    CHECK(object.GetRenderMode() == soft3d::ObjectRenderMode::SecondaryStreams);
    CHECK(object.GetRenderCallbackMode() == soft3d::ObjectRenderMode::Normal);
    object.SetRenderMode(soft3d::ObjectRenderMode::Normal);
    for (std::size_t index = 0; index < object.GetModel()->GetObjects().size(); ++index) {
        object.SetMaterialBlendMode(static_cast<uint32_t>(index),
                                    object.GetModel()->GetObjects()[index].blendMode);
    }
    object.SetTransformMode(1);
    CHECK(object.GetRenderCallbackMode() == soft3d::ObjectRenderMode::SecondaryStreams);
    CHECK(object.GetRenderMode() == soft3d::ObjectRenderMode::Normal);
    object.SetTransformMode(2);
    CHECK(object.GetRenderCallbackMode() == soft3d::ObjectRenderMode::Wireframe);
    CHECK(object.GetRenderMode() == soft3d::ObjectRenderMode::Normal);
    object.SetTransformMode(1);
    renderer.Clear(0x1111);
    object.Render();
    CHECK(std::equal(normalFrame.begin(), normalFrame.end(), pixels));
    const int32_t time = object.GetAnimationTime();
    object.AdvanceAnimation();
    CHECK(object.GetAnimationTime() != time);
#endif
}

void TestObjectReloadState()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager manager;
    const std::filesystem::path archive = SOFT3D_TEST_ARCHIVE;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::Renderer renderer(32, 32);
    soft3d::Object object(&renderer);
    CHECK(object.Load(&manager, u"cg_bully_tuomao_a", 0) == soft3d::S3D_OK);
    CHECK(object.LoadMaterials(0) == soft3d::S3D_OK);
    const soft3d::ObjectBounds initialSecondary = object.GetSecondaryBounds();
    CHECK(initialSecondary.minimum.x == 0 && initialSecondary.minimum.y == 0 &&
          initialSecondary.minimum.z == 0 && initialSecondary.maximum.x == 0 &&
          initialSecondary.maximum.y == 0 && initialSecondary.maximum.z == 0);

    const std::array<soft3d::Fixed, 4> intensity = {0x1111, 0x8888, 0x4444, 0x101};
    object.SetMaterialIntensityState(0, intensity[0], intensity[1], intensity[2], intensity[3]);
    object.SetMaterialTextureOffset(0, 0x1234, 0x5678);
    object.SetMaterialTextureScroll(0, 0x111, 0x222);
    object.SetMaterialBlendMode(0, 2);
    object.SetAnimationPaused(true);
    const soft3d::Texture* texture = object.GetMaterialTexture(0);
    CHECK(object.Load(&manager, u"cg_bully_tuomao_a", 0) == soft3d::S3D_OK);
    CHECK(object.GetAnimation() == nullptr && object.IsAnimationPaused());
    CHECK(object.GetMaterialIntensityState(0) == intensity);
    const std::array<soft3d::Fixed, 4> textureState = {0x1234, 0x5678, 0x111, 0x222};
    CHECK(object.GetMaterialTextureState(0) == textureState);
    CHECK(object.GetMaterialBlendMode(0) == object.GetModel()->GetObjects()[0].blendMode);
    CHECK(object.GetMaterialTexture(0) == texture);
    const soft3d::ObjectBounds reloadedSecondary = object.GetSecondaryBounds();
    CHECK(reloadedSecondary.minimum.x == initialSecondary.minimum.x &&
          reloadedSecondary.minimum.y == initialSecondary.minimum.y &&
          reloadedSecondary.minimum.z == initialSecondary.minimum.z &&
          reloadedSecondary.maximum.x == initialSecondary.maximum.x &&
          reloadedSecondary.maximum.y == initialSecondary.maximum.y &&
          reloadedSecondary.maximum.z == initialSecondary.maximum.z);

    auto* animation = dynamic_cast<soft3d::Animation*>(manager.GetResource(
        soft3d::ResourceAnimation, 0, u"cg_bully_cc_aa"));
    CHECK(animation != nullptr);
    object.SetAnimation(animation);
    CHECK(object.Load(&manager, u"p19_missing_model", 0) == soft3d::S3D_FILE);
    CHECK(object.GetModel() == nullptr);
    CHECK(object.GetAnimation() == animation);
    CHECK(object.GetMaterialTexture(0) == texture);
    renderer.Clear(0x1111);
    object.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::all_of(pixels, pixels + 32 * 32,
                      [](uint32_t pixel) { return pixel == 0x1111; }));
#endif
}

} // namespace

int main()
{
    try {
        TestFixedMath();
        TestTextureResize();
        TestStxPaletteAlignment();
        TestStxPixelDepths();
        TestLensflare();
        TestBillboardGroup();
        TestFakeShadow();
        TestGunFire();
        TestObjectApi();
        TestMatrixPaletteIndex();
        TestProjectionAccumulationOrder();
        TestFarClipOwnership();
        TestSecondaryMatrixPaletteIndex();
        TestRealLamp();
        TestRealObject();
        TestObjectReloadState();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "effect and object tests passed\n";
    return 0;
}
