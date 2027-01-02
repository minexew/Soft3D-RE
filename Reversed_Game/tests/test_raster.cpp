#include "soft3d/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

namespace soft3d {

struct RasterTestAccess {
    using Vertex = Raster::Vertex;
    using AttributeDeltas = Raster::AttributeDeltas;
    static void DrawPixel(Raster& raster, int32_t y, int32_t leftX, int32_t rightX,
                          Fixed depth, int32_t intensity)
    {
        Raster::Edge left;
        left.x = leftX;
        left.inverseDepth = depth;
        left.intensity = intensity;
        Raster::Edge right;
        right.x = rightX;
        right.inverseDepth = depth;
        right.intensity = intensity;
        const Raster::AttributeDeltas deltas{};
        raster.DrawSpan(y, left, right, deltas);
    }

    static Raster::AttributeDeltas ComputeAttributeDeltas(const Raster& raster,
        const Raster::Vertex& first, const Raster::Vertex& second, const Raster::Vertex& third,
        int32_t area)
    {
        return raster.ComputeAttributeDeltas(first, second, third, area);
    }

    static std::array<int32_t, 8> AdvanceFour()
    {
        Raster::Edge edge;
        edge.x = 4;
        edge.error = -1;
        edge.step = 2;
        edge.errorStep = 1;
        edge.height = 3;
        const Raster::AttributeDeltas deltas{};
        std::array<int32_t, 8> result{};
        for (std::size_t index = 0; index < 4; ++index) {
            edge.Advance(deltas);
            result[index * 2] = edge.x;
            result[index * 2 + 1] = edge.error;
        }
        return result;
    }
};

struct RendererTestAccess {
    static std::vector<Renderer::Vertex> ClipScreenEdges(
        Renderer& renderer, const std::vector<Renderer::Vertex>& polygon, uint16_t flags,
        std::vector<uint32_t>& stageOrder)
    {
        return renderer.ClipScreenEdges(polygon, flags, &stageOrder);
    }

    static void RasterizePolygon(Renderer& renderer, const std::vector<Renderer::Vertex>& polygon,
                                 bool directTriangle)
    {
        renderer.RasterizePolygon(polygon, directTriangle);
    }

    static Renderer::Vertex TransformVertex(Renderer& renderer, const soft3d::SojVertices& vertices,
                                            const soft3d::SojVertices* secondary = nullptr)
    {
        renderer.PrepareDrawState(vertices.format |
                                  (secondary != nullptr ? secondary->format : 0));
        return renderer.TransformVertex(vertices, 0, {}, secondary);
    }
};

} // namespace soft3d

namespace {

void Check(bool condition, int line)
{
    if (!condition) {
        throw std::runtime_error("check failed at line " + std::to_string(line));
    }
}

#define CHECK(condition) Check((condition), __LINE__)

using soft3d::Fixed;
using soft3d::RasterVertex;
using soft3d::Renderer;
using soft3d::Texture;

RasterVertex Vertex(int32_t x, int32_t y, Fixed depth = 0x1000)
{
    RasterVertex result;
    result.x = soft3d::ShiftLeftFixed(x, 16);
    result.y = soft3d::ShiftLeftFixed(y, 16);
    result.inverseDepth = depth;
    return result;
}

void Triangle(Renderer& renderer, uint16_t color = 0xf800, Fixed depth = 0x1000)
{
    renderer.GetRaster().SetFlatColor(color);
    renderer.GetRaster().RasterizeTriangle(Vertex(1, 1, depth), Vertex(1, 4, depth),
                                           Vertex(4, 4, depth));
}

uint32_t Pixel(Renderer& renderer, int32_t x, int32_t y)
{
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    return pixels[y * 6 + x];
}

void Append32(std::vector<uint8_t>& bytes, uint32_t value)
{
    const std::size_t offset = bytes.size();
    bytes.resize(offset + 4);
    std::memcpy(bytes.data() + offset, &value, 4);
}

std::unique_ptr<Texture> MakeTexture(bool colorKey = false, bool detail = false,
                                     int uniformValue = -1)
{
    auto texture = std::make_unique<Texture>();
    std::vector<uint8_t> bytes;
    const uint32_t type = detail ? 0x10 : 0x40;
    const int16_t transparent = colorKey ? 0 : -1;
    Append32(bytes, (detail ? 0U : 2U) | (type << 8) |
                    (static_cast<uint32_t>(static_cast<uint16_t>(transparent)) << 16));
    Append32(bytes, 2);
    Append32(bytes, 2);
    std::array<uint8_t, 4> pixels = detail
        ? std::array<uint8_t, 4>{0, 31, 2, 16}
        : std::array<uint8_t, 4>{0, 1, 1, 0};
    if (uniformValue >= 0) {
        pixels.fill(static_cast<uint8_t>(uniformValue));
    }
    if (!detail) {
        const std::size_t palette = bytes.size();
        bytes.resize(palette + 128, 0);
        for (uint8_t index = 0; index < 2; ++index) {
            for (uint8_t intensity = 0; intensity < 32; ++intensity) {
                const uint16_t color = static_cast<uint16_t>(0x1000 + index * 0x40 + intensity);
                std::memcpy(bytes.data() + palette + (index * 32 + intensity) * 2, &color, 2);
            }
        }
        bytes.insert(bytes.end(), pixels.begin(), pixels.end());
        auto setColor = [&](uint8_t index, uint8_t intensity, uint16_t color) {
            std::memcpy(bytes.data() + palette + (index * 32 + intensity) * 2, &color, 2);
        };
        setColor(0, 0, 0x07e0);
        setColor(0, 15, 0x001f);
        setColor(0, 31, 0xffff);
        setColor(1, 0, 0x2104);
        setColor(1, 15, 0xf800);
        setColor(1, 31, 0xffe0);
    } else {
        bytes.insert(bytes.end(), pixels.begin(), pixels.end());
    }
    CHECK(texture->ParseStx(bytes.data()) == soft3d::S3D_OK);
    return texture;
}

uint32_t RenderSelector(int selector, uint32_t old = 0x00004444, uint8_t index = 1,
                        uint8_t alpha = 16, int32_t intensity = 0x0f00, Fixed depth = 0x1000)
{
    const int group = selector / 25;
    const int within = selector % 25;
    const bool textured = within >= 5;
    const int operation = within % 5;
    const bool useDetail = operation == 4;
    const bool colorKey = within >= 15;
    const bool shading = (within >= 10 && within < 15) || within >= 20;
    auto texture = MakeTexture(colorKey, false, index);
    auto detail = MakeTexture(false, true, alpha);
    Renderer renderer(6, 6);
    uint32_t* pixels = reinterpret_cast<uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    std::fill(pixels, pixels + 36, old);
    auto& raster = renderer.GetRaster();
    raster.SetDepthTestEnabled(group == 1 || group == 3);
    raster.SetDepthWriteEnabled(group == 2 || group == 3);
    raster.SetTexture(textured ? texture.get() : nullptr);
    raster.SetTextureEnabled(textured);
    raster.SetDetailTexture(useDetail ? detail.get() : nullptr);
    raster.SetShadingEnabled(shading);
    raster.SetBlendMode(operation < 4 ? operation : 0);
    raster.SetFlatColor(0xf800);
    soft3d::RasterTestAccess::DrawPixel(raster, 2, 1, 2, depth, intensity);
    return Pixel(renderer, 1, 2);
}

void SetDepthProjection(Renderer& renderer)
{
    soft3d::Matrix4 projection = soft3d::Matrix4::Identity();
    projection.values[11] = soft3d::fixedOne;
    projection.values[15] = 0;
    renderer.SetProjectionMatrix(projection);
}

void TestCoverageAndDepth()
{
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0x1111);
    Triangle(renderer);
    CHECK(Pixel(renderer, 1, 2) == 0x0010f800);
    CHECK(Pixel(renderer, 1, 3) == 0x0010f800);
    CHECK(Pixel(renderer, 2, 3) == 0x0010f800);
    CHECK(Pixel(renderer, 1, 1) == 0x1111);
    CHECK(Pixel(renderer, 3, 3) == 0x1111);

    renderer.GetRaster().SetDepthWriteEnabled(false);
    Triangle(renderer, 0x07e0, 0x2000);
    CHECK(Pixel(renderer, 1, 2) == 0x001007e0);
    Triangle(renderer, 0x001f, 0x0800);
    CHECK(Pixel(renderer, 1, 2) == 0x001007e0);
    renderer.GetRaster().SetDepthTestEnabled(false);
    Triangle(renderer, 0x001f, 0x0800);
    CHECK(Pixel(renderer, 1, 2) == 0x0010001f);
    renderer.GetRaster().SetDepthWriteEnabled(true);
    Triangle(renderer, 0xffff, 0x0800);
    CHECK(Pixel(renderer, 1, 2) == 0x0008ffff);
}

void TestFlatBlends()
{
    constexpr std::array<uint16_t, 4> expected = {0xf800, 0xedd6, 0xf3ef, 0xe9e7};
    for (uint32_t mode = 0; mode < 4; ++mode) {
        Renderer renderer(6, 6);
        SetDepthProjection(renderer);
        renderer.Clear(0);
        uint32_t* pixels = reinterpret_cast<uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
        for (uint32_t index = 0; index < 36; ++index) {
            pixels[index] = 0x00300000U | 0xffffU;
        }
        renderer.GetRaster().SetDepthTestEnabled(false);
        renderer.GetRaster().SetDepthWriteEnabled(false);
        renderer.GetRaster().SetBlendMode(mode);
        Triangle(renderer, 0xf800);
        CHECK(Pixel(renderer, 1, 2) == (0x00300000U | expected[mode]));
    }
}

void TestTextureKeyLightingAndDetail()
{
    auto texture = MakeTexture();
    auto detail = MakeTexture(false, true);
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0x4444);
    renderer.GetRaster().SetTexture(texture.get());
    renderer.GetRaster().SetTextureEnabled(true);
    Triangle(renderer);
    CHECK(Pixel(renderer, 1, 2) == 0x0010001f);

    renderer.Clear(0x4444);
    RasterVertex first = Vertex(1, 1);
    RasterVertex second = Vertex(1, 4);
    RasterVertex third = Vertex(4, 4);
    first.u = second.u = third.u = 0x10000;
    renderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(renderer, 1, 2) == 0x0010f800);
    first.u = second.u = third.u = -0x30000;
    renderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(renderer, 1, 2) == 0x0010f800);

    auto keyed = MakeTexture(true);
    Renderer keyRenderer(6, 6);
    keyRenderer.SetProjectionMatrix(soft3d::Matrix4::Identity());
    keyRenderer.Clear(0x4444);
    keyRenderer.GetRaster().SetTexture(keyed.get());
    keyRenderer.GetRaster().SetTextureEnabled(true);
    Triangle(keyRenderer, 0, 0x1000);
    CHECK(Pixel(keyRenderer, 1, 2) == 0x4444);
    first.u = second.u = third.u = 0x10000;
    keyRenderer.GetRaster().SetDepthWriteEnabled(false);
    keyRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(keyRenderer, 1, 2) == 0x0000f800);

    Renderer lightRenderer(6, 6);
    lightRenderer.SetProjectionMatrix(soft3d::Matrix4::Identity());
    lightRenderer.Clear(0);
    lightRenderer.GetRaster().SetTexture(texture.get());
    lightRenderer.GetRaster().SetTextureEnabled(true);
    lightRenderer.GetRaster().SetShadingEnabled(true);
    first.intensity = second.intensity = third.intensity = 0;
    first.u = second.u = third.u = 0;
    lightRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(lightRenderer, 1, 2) == 0x00101002);
    lightRenderer.GetRaster().SetDepthTestEnabled(false);
    first.intensity = second.intensity = third.intensity = -0x1000000;
    lightRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(lightRenderer, 1, 2) == 0x00101002);
    first.intensity = second.intensity = third.intensity = 0x8000;
    lightRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(lightRenderer, 1, 2) == 0x00101002);
    first.intensity = second.intensity = third.intensity = 0x1f000000;
    lightRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(lightRenderer, 1, 2) == 0x0010ffff);

    Renderer detailRenderer(6, 6);
    detailRenderer.SetProjectionMatrix(soft3d::Matrix4::Identity());
    detailRenderer.Clear(0x4444);
    detailRenderer.GetRaster().SetTexture(texture.get());
    detailRenderer.GetRaster().SetTextureEnabled(true);
    detailRenderer.GetRaster().SetDetailTexture(detail.get());
    detailRenderer.GetRaster().SetDepthWriteEnabled(false);
    Triangle(detailRenderer);
    CHECK(Pixel(detailRenderer, 1, 2) == 0x4444);
    first.u = second.u = third.u = 0x10000;
    detailRenderer.GetRaster().RasterizeTriangle(first, second, third);
    CHECK(Pixel(detailRenderer, 1, 2) == 0x0000f800);
}

void TestSpecializedDepthComparison()
{
    auto texture = MakeTexture();
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0);
    uint32_t* pixels = reinterpret_cast<uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    for (uint32_t index = 0; index < 36; ++index) {
        pixels[index] = 0x80004444U;
    }
    renderer.GetRaster().SetTexture(texture.get());
    renderer.GetRaster().SetTextureEnabled(true);
    Triangle(renderer);
    CHECK(Pixel(renderer, 1, 2) == 0x0010001f);
}

void FillSurface(soft3d::SojSurface& surface, uint32_t format, uint32_t primitiveType = 4)
{
    surface.primitiveType = primitiveType;
    surface.primitiveCount = 1;
    surface.vertices.format = format;
    surface.vertices.vertexCount = 3;
    surface.vertices.strideBytes = format == 1 ? 12 : format == 5 ? 20 : 32;
    surface.vertices.dataByteSize = surface.vertices.strideBytes * 3;
    surface.vertices.data.resize(surface.vertices.dataByteSize);
    const std::array<soft3d::Vec3, 3> positions = {{
        {-0x18000, -0x18000, 0x30000},
        {0x18000, -0x18000, 0x30000},
        {-0x18000, 0x18000, 0x30000},
    }};
    for (uint32_t index = 0; index < 3; ++index) {
        uint8_t* output = surface.vertices.data.data() + index * surface.vertices.strideBytes;
        std::memcpy(output, &positions[index], 12);
        if ((format & 2) != 0) {
            const soft3d::Vec3 normal = {0, -soft3d::fixedOne, 0};
            std::memcpy(output + 12, &normal, 12);
        }
        if ((format & 4) != 0) {
            std::memset(output + surface.vertices.strideBytes - 8, 0, 8);
        }
    }
    const std::array<uint16_t, 3> indices = {0, 1, 2};
    surface.indices.data.resize(6);
    std::memcpy(surface.indices.data.data(), indices.data(), 6);
}

void TestHomogeneousVertexDepth()
{
    const soft3d::Matrix4 view{{
        65549, 0, 0, 0,
        0, 39449, -52341, 0,
        0, 52352, 39442, 0,
        12464385, -6458097, -5313629, 65536,
    }};
    const soft3d::Matrix4 projection{{
        118667, 0, 0, 0,
        0, 158223, 0, 0,
        0, 0, 66007, 65536,
        0, 0, -66007, 0,
    }};
    const soft3d::Matrix4 model{{
        52029, 0, 0, 0,
        0, 52029, 0, 0,
        0, 0, 52029, 0,
        -12451840, -558255, 8480358, 65536,
    }};
    soft3d::SojVertices vertices;
    vertices.format = 1;
    vertices.vertexCount = 1;
    vertices.strideBytes = 12;
    vertices.dataByteSize = 12;
    vertices.data.resize(12);
    const soft3d::Vec3 position{211993, -16105, 0};
    std::memcpy(vertices.data.data(), &position, sizeof(position));

    Renderer ordinary(320, 240);
    ordinary.SetViewMatrix(view);
    ordinary.SetProjectionMatrix(projection);
    ordinary.SetModelMatrix(model);
    const auto ordinaryVertex = soft3d::RendererTestAccess::TransformVertex(ordinary, vertices);
    CHECK(ordinaryVertex.camera.x == 323146);
    CHECK(ordinaryVertex.camera.y == -66476);
    CHECK(ordinaryVertex.camera.z == 246232);
    CHECK(ordinaryVertex.clipFlags == 2);

    soft3d::SojVertices secondary;
    secondary.format = 8;
    secondary.vertexCount = 1;
    secondary.strideBytes = 4;
    secondary.dataByteSize = 4;
    secondary.data.resize(4);
    Renderer streams(320, 240);
    streams.SetViewMatrix(view);
    streams.SetProjectionMatrix(projection);
    streams.SetModelMatrix(model);
    const auto streamVertex = soft3d::RendererTestAccess::TransformVertex(streams, vertices,
                                                                          &secondary);
    CHECK(streamVertex.camera.x == ordinaryVertex.camera.x);
    CHECK(streamVertex.camera.y == ordinaryVertex.camera.y);
    CHECK(streamVertex.camera.z == ordinaryVertex.camera.z);
    CHECK(streamVertex.clipFlags == ordinaryVertex.clipFlags);
}

void TestNativeRendererDefaults()
{
    Renderer nativeProjection(320, 240);
    const std::array<soft3d::Fixed, 16> nativeMatrix = {
        118667, 0, 0, 0, 0, 158223, 0, 0,
        0, 0, 66007, 65536, 0, 0, -66007, 0,
    };
    CHECK(nativeProjection.GetProjectionMatrix().values == nativeMatrix);

    Renderer renderer(8, 8);
    const soft3d::Matrix4 expected = soft3d::PerspectiveTanMatrixPositiveDepth(
        0x400, soft3d::fixedOne, soft3d::fixedOne, 0x8c0000);
    CHECK(renderer.GetProjectionMatrix().values == expected.values);
    CHECK(renderer.GetViewProjectionMatrix().values == expected.values);

    SetDepthProjection(renderer);
    renderer.SetDepthTestEnabled(false);
    renderer.SetFlatColor(0xf800);
    soft3d::SojSurface surface;
    FillSurface(surface, 1);
    renderer.Clear(0);
    renderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    CHECK(std::none_of(pixels, pixels + 64,
                       [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
    renderer.SetCullMode(0);
    renderer.Clear(0);
    renderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
    CHECK(std::any_of(pixels, pixels + 64,
                      [](uint32_t pixel) { return (pixel & 0xffff) == 0xf800; }));
}

void TestRendererStatesAndEntryPoints()
{
    auto texture = MakeTexture();
    for (uint32_t mode = 0; mode < 2; ++mode) {
        Renderer renderer(8, 8);
        SetDepthProjection(renderer);
        renderer.SetCullMode(0);
        renderer.Clear(0);
        soft3d::SojSurface surface;
        FillSurface(surface, 5);
        renderer.SetTexture(texture.get());
        renderer.SetDepthTestEnabled(false);
        renderer.SetTextureOffset(mode == 0 ? 0x10000 : 0, 0);
        renderer.DrawSequential(surface.vertices, 4, 0, 1);
        const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
            renderer.GetCurrentTexture()->GetPixels());
        bool found = false;
        for (uint32_t index = 0; index < 64; ++index) {
            if ((pixels[index] & 0xffff) == (mode == 0 ? 0xf800 : 0x001f)) {
                found = true;
            }
        }
        CHECK(found);
    }

    Renderer environment(8, 8);
    SetDepthProjection(environment);
    environment.SetCullMode(0);
    environment.Clear(0);
    soft3d::SojSurface normalSurface;
    FillSurface(normalSurface, 7);
    environment.SetTexture(texture.get());
    environment.SetTextureCoordinateMode(3);
    environment.SetLightingEnabled(false);
    environment.SetDepthTestEnabled(false);
    environment.DrawIndexed(normalSurface.vertices, normalSurface.indices, 4, 0, 1);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        environment.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 64, [](uint32_t pixel) {
        return (pixel & 0xffff) == 0xf800;
    }));

    Renderer streams(8, 8);
    SetDepthProjection(streams);
    streams.SetCullMode(0);
    streams.Clear(0);
    soft3d::SojSurface primary;
    FillSurface(primary, 1);
    soft3d::SojVertices secondary;
    secondary.format = 4;
    secondary.strideBytes = 8;
    secondary.vertexCount = 3;
    secondary.dataByteSize = 24;
    secondary.data.resize(24);
    for (uint32_t index = 0; index < 3; ++index) {
        const Fixed uv[2] = {0x10000, 0};
        std::memcpy(secondary.data.data() + index * 8, uv, 8);
    }
    streams.SetTexture(texture.get());
    streams.SetDepthTestEnabled(false);
    streams.DrawIndexedTextured(primary.vertices, secondary, primary.indices, 4, 0, 1);
    pixels = reinterpret_cast<const uint32_t*>(streams.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 64, [](uint32_t pixel) {
        return (pixel & 0xffff) == 0xf800;
    }));

    for (uint32_t primitiveType = 4; primitiveType <= 6; ++primitiveType) {
        Renderer primitiveRenderer(8, 8);
        SetDepthProjection(primitiveRenderer);
        primitiveRenderer.SetCullMode(0);
        primitiveRenderer.Clear(0);
        soft3d::SojSurface surface;
        FillSurface(surface, 1, primitiveType);
        primitiveRenderer.SetFlatColor(0xf800);
        primitiveRenderer.SetDepthTestEnabled(false);
        primitiveRenderer.DrawIndexed(surface.vertices, surface.indices, primitiveType, 0, 1);
        pixels = reinterpret_cast<const uint32_t*>(
            primitiveRenderer.GetCurrentTexture()->GetPixels());
        CHECK(std::any_of(pixels, pixels + 64, [](uint32_t pixel) {
            return (pixel & 0xffff) == 0xf800;
        }));
    }
}

void TestClippingAndCulling()
{
    for (uint32_t cullMode = 0; cullMode < 3; ++cullMode) {
        Renderer renderer(8, 8);
        SetDepthProjection(renderer);
        renderer.SetCullMode(0);
        renderer.Clear(0);
        soft3d::SojSurface surface;
        FillSurface(surface, 1);
        soft3d::SojObject material{};
        material.color = 0xf800;
        material.cullMode = cullMode;
        renderer.DrawIndexedSurface(surface, &material, nullptr, nullptr);
        const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
            renderer.GetCurrentTexture()->GetPixels());
        const bool found = std::any_of(pixels, pixels + 64, [](uint32_t pixel) {
            return (pixel & 0xffff) == 0xf800;
        });
        CHECK(found == (cullMode != 2));
    }

    Renderer nearRenderer(8, 8);
    SetDepthProjection(nearRenderer);
    nearRenderer.SetCullMode(0);
    nearRenderer.Clear(0);
    soft3d::SojSurface surface;
    FillSurface(surface, 1);
    const std::array<soft3d::Vec3, 3> positions = {{
        {-0x8000, -0x8000, 0},
        {0x8000, -0x8000, 0x20000},
        {-0x8000, 0x8000, 0x20000},
    }};
    for (uint32_t index = 0; index < 3; ++index) {
        std::memcpy(surface.vertices.data.data() + index * 12, &positions[index], 12);
    }
    nearRenderer.SetFlatColor(0xf800);
    nearRenderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        nearRenderer.GetCurrentTexture()->GetPixels());
    CHECK(std::any_of(pixels, pixels + 64, [](uint32_t pixel) {
        return (pixel & 0xffff) == 0xf800;
    }));

    Renderer farRenderer(8, 8);
    SetDepthProjection(farRenderer);
    farRenderer.SetCullMode(0);
    farRenderer.Clear(0x4444);
    FillSurface(surface, 1);
    for (uint32_t index = 0; index < 3; ++index) {
        const soft3d::Vec3 position = {0, 0, 0x900000};
        std::memcpy(surface.vertices.data.data() + index * 12, &position, 12);
    }
    farRenderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
    pixels = reinterpret_cast<const uint32_t*>(farRenderer.GetCurrentTexture()->GetPixels());
    CHECK(std::all_of(pixels, pixels + 64, [](uint32_t pixel) { return pixel == 0x4444; }));
}

void TestVerticalScreenClipping()
{
    const auto render = [](const std::array<soft3d::Vec3, 3>& positions) {
        Renderer renderer(8, 8);
        SetDepthProjection(renderer);
        renderer.Clear(0x1111);
        renderer.SetCullMode(0);
        renderer.SetDepthTestEnabled(false);
        renderer.SetDepthWriteEnabled(false);
        renderer.SetFlatColor(0xf800);
        soft3d::SojSurface surface;
        FillSurface(surface, 1);
        for (uint32_t index = 0; index < 3; ++index) {
            std::memcpy(surface.vertices.data.data() + index * 12, &positions[index], 12);
        }
        renderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
        const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
            renderer.GetCurrentTexture()->GetPixels());
        std::array<uint16_t, 64> colors{};
        for (std::size_t index = 0; index < colors.size(); ++index) {
            colors[index] = static_cast<uint16_t>(pixels[index]);
        }
        return colors;
    };
    const auto check = [&render](const std::array<soft3d::Vec3, 3>& positions,
                                 const char* expected) {
        const auto colors = render(positions);
        for (std::size_t index = 0; index < colors.size(); ++index) {
            CHECK((colors[index] == 0xf800) == (expected[index] == '#'));
        }
    };
    check({{{0, 0x30000, 0x30000}, {-0x10000, -0x10000, 0x30000},
            {0x10000, -0x10000, 0x30000}}},
          "........"
          "........"
          "....#..."
          "....#..."
          "....##.."
          "....##.."
          "........"
          "........");
    check({{{0, -0x30000, 0x30000}, {0x10000, 0x10000, 0x30000},
            {-0x10000, 0x10000, 0x30000}}},
          "........"
          "........"
          "........"
          "...###.."
          "....##.."
          "....##.."
          "....#..."
          "....#...");
}

void TestSelectedPathMatrix()
{
    auto texture = MakeTexture();
    auto keyed = MakeTexture(true);
    auto detail = MakeTexture(false, true);
    for (bool depthTest : {false, true}) {
        for (bool depthWrite : {false, true}) {
            for (bool textured : {false, true}) {
                for (bool colorKey : {false, true}) {
                    for (bool shading : {false, true}) {
                        for (bool useDetail : {false, true}) {
                            if (!textured && (colorKey || shading || useDetail)) continue;
                            if (!colorKey && !shading && useDetail) continue;
                            for (uint32_t blend = 0; blend < 4; ++blend) {
                                if (useDetail && blend != 0) continue;
                                Renderer renderer(6, 6);
        SetDepthProjection(renderer);
                                renderer.Clear(0x4444);
                                renderer.GetRaster().SetDepthTestEnabled(depthTest);
                                renderer.GetRaster().SetDepthWriteEnabled(depthWrite);
                                renderer.GetRaster().SetTexture(textured
                                    ? (colorKey ? keyed.get() : texture.get()) : nullptr);
                                renderer.GetRaster().SetTextureEnabled(textured);
                                renderer.GetRaster().SetDetailTexture(useDetail ? detail.get() : nullptr);
                                renderer.GetRaster().SetShadingEnabled(shading);
                                renderer.GetRaster().SetBlendMode(blend);
                                Triangle(renderer, 0xf800, 0x1000);
                                const bool unchanged = colorKey || useDetail;
                                const uint32_t pixel = Pixel(renderer, 1, 2);
                                if ((((pixel & 0xffff) == 0x4444) != unchanged)) {
                                    std::cerr << "path mismatch: depthTest=" << depthTest
                                        << " depthWrite=" << depthWrite << " textured=" << textured
                                        << " key=" << colorKey << " shading=" << shading
                                        << " detail=" << useDetail << " blend=" << blend
                                        << std::hex << " pixel=" << pixel << "\n";
                                }
                                CHECK(((pixel & 0xffff) == 0x4444) == unchanged);
                            }
                        }
                    }
                }
            }
        }
    }
}

void TestNativeSelectorPixels()
{
    constexpr std::array<uint32_t, 100> expected = {
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0000f800U, 0x00006b23U, 0x00009a22U, 0x0000c101U, 0x00009a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
        0x0010f800U, 0x00106b23U, 0x00109a22U, 0x0010c101U, 0x00109a22U,
    };
    for (int selector = 0; selector < 100; ++selector) {
        const uint32_t actual = RenderSelector(selector);
        if (actual != expected[selector]) {
            std::cerr << "selector " << selector << " mismatch\n";
        }
        CHECK(actual == expected[selector]);
    }

    CHECK(RenderSelector(65, 0x12345678, 0) == 0x12345678U);
    CHECK(RenderSelector(59, 0x00005678, 1, 0) == 0x00105678U);
    CHECK(RenderSelector(84, 0x00005678, 1, 0) == 0x00105678U);
    CHECK(RenderSelector(99, 0x00005678, 1, 0) == 0x00105678U);
    CHECK(RenderSelector(90, 0x80004444) == 0x80004444U);
    CHECK(RenderSelector(95, 0x80004444) == 0x80004444U);
    CHECK(RenderSelector(80, 0x80004444) == 0x0010f800U);
    CHECK(RenderSelector(85, 0x80004444) == 0x0010f800U);
    CHECK(RenderSelector(85, 0x00004444, 1, 16, 0) == 0x00101001U);
    CHECK(RenderSelector(85, 0x00004444, 1, 16, -0x100) == 0x00101001U);
    CHECK(RenderSelector(80, 0x5bce8aa7, 1, 16, 0x0f00, 0x9bbc00) == 0x5bce8aa7U);
    CHECK(RenderSelector(85, 0x5bce8aa7, 1, 16, 0x0f00, 0x9bbc00) == 0x5bce8aa7U);
    CHECK(RenderSelector(27, 0x00100080, 1, 16, 0x0f00, 0x1001) == 0x00107840U);
    CHECK(RenderSelector(29, 0x00100080, 1, 16, 0x0f00, 0x1001) == 0x00107840U);
    CHECK(RenderSelector(77, 0x00100080, 1, 16, 0x0f00, 0x1001) == 0x00100080U);
    // Intentional portable safety fallback; native malformed memory behavior is UNVERIFIED.
    CHECK(RenderSelector(60, 0x00004444, 1, 16, -0x100) == 0x00102104U);
    CHECK(RenderSelector(59, 0x00004444, 1, 1) == 0x00104444U);
    CHECK(RenderSelector(59, 0x00004444, 1, 2) == 0x00104be3U);
    CHECK(RenderSelector(59, 0x00004444, 1, 30) == 0x0010e840U);
    CHECK(RenderSelector(59, 0x00004444, 1, 31) == 0x0010f800U);
}

void TestDepthClampField()
{
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0);
    // XBB-395: reciprocal depth receives bias without a 0x200 clamp.
    Triangle(renderer, 0xf800, 0x0100);
    CHECK(Pixel(renderer, 1, 2) == 0x0001f800U);
}

void TestClippedPolygonIntensityClamp()
{
    auto texture = MakeTexture();
    Renderer original(6, 6);
    original.Clear(0);
    original.GetRaster().SetTexture(texture.get());
    original.GetRaster().SetTextureEnabled(true);
    original.GetRaster().SetShadingEnabled(true);
    std::vector<soft3d::Renderer::Vertex> polygon(3);
    polygon[0].x = 1;
    polygon[0].y = 1;
    polygon[1].x = 1;
    polygon[1].y = 4;
    polygon[2].x = 4;
    polygon[2].y = 4;
    for (auto& vertex : polygon) {
        vertex.inverseDepth = 0x1000;
        vertex.intensity = 0x8000;
    }
    // XBB-397: Raster_PrepareClippedPolygon clamps fixed 0x8000 before integer conversion.
    soft3d::RendererTestAccess::RasterizePolygon(original, polygon, false);
    CHECK(Pixel(original, 1, 2) == 0x001007e0U);

    Renderer fan(6, 6);
    fan.Clear(0);
    fan.GetRaster().SetTexture(texture.get());
    fan.GetRaster().SetTextureEnabled(true);
    fan.GetRaster().SetShadingEnabled(true);
    polygon.push_back({});
    polygon.back().x = 4;
    polygon.back().y = 1;
    polygon.back().inverseDepth = 0x1000;
    polygon.back().intensity = 0x8000;
    // XBB-395: the fan uses Raster_PrepareTriangle, which clamps integer intensity to 0x200.
    soft3d::RendererTestAccess::RasterizePolygon(fan, polygon, true);
    CHECK(Pixel(fan, 1, 2) == 0x00101002U);

    for (const soft3d::Fixed intensity : {0x8000, 0}) {
        Renderer direct(6, 6);
        direct.Clear(0);
        direct.GetRaster().SetTexture(texture.get());
        direct.GetRaster().SetTextureEnabled(true);
        direct.GetRaster().SetShadingEnabled(true);
        std::vector<soft3d::Renderer::Vertex> triangle(3);
        triangle[0].x = 1;
        triangle[0].y = 1;
        triangle[1].x = 1;
        triangle[1].y = 4;
        triangle[2].x = 4;
        triangle[2].y = 4;
        for (auto& vertex : triangle) {
            vertex.inverseDepth = 0x1000;
            vertex.intensity = intensity;
        }
        // Unclipped triangles use Raster_PrepareTriangle: integer conversion precedes the 0x200 clamp.
        soft3d::RendererTestAccess::RasterizePolygon(direct, triangle, true);
        CHECK(Pixel(direct, 1, 2) == 0x00101002U);
    }
}

void TestNativeAttributeDeltas()
{
    struct DeltaCase {
        std::array<soft3d::RasterTestAccess::Vertex, 3> vertices;
        int32_t area;
        soft3d::RasterTestAccess::AttributeDeltas expected;
    };
    const auto make = [](std::array<soft3d::RasterTestAccess::Vertex, 3> vertices, int32_t area,
                         soft3d::RasterTestAccess::AttributeDeltas expected) {
        return DeltaCase{vertices, area, expected};
    };
    const std::array<DeltaCase, 7> cases = {
        make({soft3d::RasterTestAccess::Vertex{13, 40, 8437397, -57383, 17763, 32768},
              soft3d::RasterTestAccess::Vertex{46, 48, 5076579, 25213, 185672, 32768},
              soft3d::RasterTestAccess::Vertex{11, 9, 7684341, 161715, -87463, 32768}},
             1007, {-414, 118, 16, -28, 16, 11, 0, 0}),
        make({soft3d::RasterTestAccess::Vertex{100, 50, 90000, 1000, 2000, 512},
              soft3d::RasterTestAccess::Vertex{101, 57, 92000, 1500, 5000, 768},
              soft3d::RasterTestAccess::Vertex{104, 52, 91000, 3000, 1000, 640}},
             26, {0, 0, 0, 0, -1, 0, 0, 0}),
        make({soft3d::RasterTestAccess::Vertex{0, 0, 100000, 0, 0, 512},
              soft3d::RasterTestAccess::Vertex{300, 900, 120000, 40000, 20000, 1024},
              soft3d::RasterTestAccess::Vertex{1200, 150, 140000, 80000, 5000, 2048}},
             1035000, {7953, 2882, 15904, 5783, 372, 5427, 314, 37}),
        make({soft3d::RasterTestAccess::Vertex{190, 60, 220000, 20000, -5000, 1100},
              soft3d::RasterTestAccess::Vertex{50, 40, 200000, -1000, 3000, 700},
              soft3d::RasterTestAccess::Vertex{90, 180, 250000, 7000, 50000, 2000}},
             18800, {126, 434, 194, 19, -145, 483, 2, 11}),
        make({soft3d::RasterTestAccess::Vertex{153, 80, 305152, 0, -2097152, 512},
              soft3d::RasterTestAccess::Vertex{174, 85, 311296, 2129920, -2097152, 1024},
              soft3d::RasterTestAccess::Vertex{144, 92, 321536, 0, 0, 512}},
             -297, {-28, 1344, 86057, 64543, -35306, 148283, 20, 15}),
        make({soft3d::RasterTestAccess::Vertex{300, 900, 120000, 40000, 20000, 1024},
              soft3d::RasterTestAccess::Vertex{0, 0, 100000, 0, 0, 512},
              soft3d::RasterTestAccess::Vertex{1200, 150, 140000, 80000, 5000, 2048}},
             -1035000, {31, 11, 63, 23, 1, 21, 1, 0}),
        make({soft3d::RasterTestAccess::Vertex{10, 10, 65536, 0, 0, 512},
              soft3d::RasterTestAccess::Vertex{10, 10, 65536, 0, 0, 512},
              soft3d::RasterTestAccess::Vertex{10, 10, 65536, 0, 0, 512}},
             0, {0, 0, 0, 0, 0, 0, 0, 0}),
    };
    soft3d::Raster raster(64, 64);
    for (const auto& test : cases) {
        const auto actual = soft3d::RasterTestAccess::ComputeAttributeDeltas(
            raster, test.vertices[0], test.vertices[1], test.vertices[2], test.area);

        CHECK(actual.depthX == test.expected.depthX);
        CHECK(actual.depthY == test.expected.depthY);
        CHECK(actual.uX == test.expected.uX);
        CHECK(actual.uY == test.expected.uY);
        CHECK(actual.vX == test.expected.vX);
        CHECK(actual.vY == test.expected.vY);
        CHECK(actual.intensityX == test.expected.intensityX);
        CHECK(actual.intensityY == test.expected.intensityY);
    }
}

void TestPositiveAreaNativePixels()
{
    Renderer renderer(64, 64);
    auto& raster = renderer.GetRaster();
    raster.SetDepthTestEnabled(true);
    raster.SetDepthWriteEnabled(true);
    raster.SetTextureEnabled(false);
    raster.SetShadingEnabled(false);
    raster.SetBlendMode(0);
    raster.SetFlatColor(0xf800);
    auto* pixels = reinterpret_cast<uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    std::fill_n(pixels, 64 * 64, 0x00010000U);
    const soft3d::RasterVertex first{soft3d::ShiftLeftFixed(13, 16), soft3d::ShiftLeftFixed(40, 16),
        8437397, -57383, 17763, 32768};
    const soft3d::RasterVertex second{soft3d::ShiftLeftFixed(46, 16), soft3d::ShiftLeftFixed(48, 16),
        5076579, 25213, 185672, 32768};
    const soft3d::RasterVertex third{soft3d::ShiftLeftFixed(11, 16), soft3d::ShiftLeftFixed(9, 16),
        7684341, 161715, -87463, 32768};
    raster.RasterizeTriangle(first, second, third, false);

    const std::array<std::array<int, 3>, 37> extents = {{
        {11, 12, 12}, {12, 12, 13}, {13, 12, 14}, {14, 12, 15}, {15, 12, 16},
        {16, 12, 17}, {17, 12, 18}, {18, 12, 19}, {19, 12, 19}, {20, 12, 20},
        {21, 12, 21}, {22, 12, 22}, {23, 12, 23}, {24, 12, 24}, {25, 13, 25},
        {26, 13, 26}, {27, 13, 27}, {28, 13, 28}, {29, 13, 28}, {30, 13, 29},
        {31, 13, 30}, {32, 13, 31}, {33, 13, 32}, {34, 13, 33}, {35, 13, 34},
        {36, 13, 35}, {37, 13, 36}, {38, 13, 37}, {39, 13, 37}, {40, 13, 38},
        {41, 18, 39}, {42, 22, 40}, {43, 26, 41}, {44, 30, 42}, {45, 34, 43},
        {46, 38, 44}, {47, 42, 45},
    }};
    int nonBackground = 0;
    for (int y = 0; y < 64; ++y) {
        for (int x = 0; x < 64; ++x) {
            bool covered = false;
            for (const auto& row : extents) {
                if (row[0] == y) {
                    covered = x >= row[1] && x <= row[2];
                    break;
                }
            }
            const uint32_t word = pixels[y * 64 + x];
            if (!covered) {
                CHECK(word == 0x00010000U);
            } else {
                ++nonBackground;
            }
        }
    }
    CHECK(nonBackground == 504);

    struct Spot {
        int x;
        int y;
        uint32_t expected;
    };
    const std::array<Spot, 20> spots = {{
        {12, 11, 0x7540f800U}, {16, 17, 0x753cf800U}, {18, 20, 0x753af800U},
        {13, 23, 0x7544f800U}, {14, 25, 0x7543f800U}, {26, 26, 0x7530f800U},
        {22, 28, 0x7537f800U}, {15, 30, 0x7544f800U}, {23, 31, 0x7537f800U},
        {30, 32, 0x752cf800U}, {16, 34, 0x7544f800U}, {20, 35, 0x753ef800U},
        {23, 36, 0x7539f800U}, {25, 37, 0x7537f800U}, {26, 38, 0x7536f800U},
        {26, 39, 0x7536f800U}, {26, 40, 0x80a9f800U}, {30, 41, 0x80a3f800U},
        {37, 42, 0x8098f800U}, {35, 44, 0x809cf800U},
    }};
    for (const auto& spot : spots) {
        CHECK(pixels[spot.y * 64 + spot.x] == spot.expected);
    }
}

void TestEdgeAdvanceSequence()
{
    // XBB-403: nonnegative uses step+1/subtract height; negative uses base step.
    const std::array<int32_t, 8> expected = {7, -3, 9, -2, 11, -1, 14, -3};
    CHECK(soft3d::RasterTestAccess::AdvanceFour() == expected);
}

void TestClipStageOrder()
{
    Renderer renderer(8, 8);
    std::vector<soft3d::Renderer::Vertex> polygon(3);
    polygon[0].x = -2;
    polygon[0].y = -2;
    polygon[1].x = -2;
    polygon[1].y = 0;
    polygon[2].x = 0;
    polygon[2].y = 6;
    std::vector<uint32_t> order;
    // XBB-390: left, right, bottom, top (near is handled by the caller first).
    soft3d::RendererTestAccess::ClipScreenEdges(renderer, polygon, 0x0f, order);
    const std::vector<uint32_t> expected = {1, 2, 8, 4};
    CHECK(order == expected);
}

void TestTextureEnableGate()
{
    auto texture = MakeTexture();
    Renderer direct(6, 6);
    direct.GetRaster().SetTexture(texture.get());
    direct.Clear(0x4444);
    Triangle(direct, 0x07e0);
    CHECK(Pixel(direct, 1, 2) == 0x001007e0U);
    direct.GetRaster().SetTextureEnabled(true);
    direct.Clear(0x4444);
    Triangle(direct, 0x07e0);
    CHECK(Pixel(direct, 1, 2) == 0x0010001fU);

    for (uint32_t format : {1U, 5U}) {
        Renderer renderer(6, 6);
        SetDepthProjection(renderer);
        renderer.SetCullMode(0);
        renderer.SetDepthTestEnabled(false);
        renderer.SetTexture(texture.get());
        renderer.SetFlatColor(0x07e0);
        soft3d::SojSurface surface;
        FillSurface(surface, format);
        renderer.DrawIndexed(surface.vertices, surface.indices, 4, 0, 1);
        const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
            renderer.GetCurrentTexture()->GetPixels());
        const uint16_t expected = format == 1 ? 0x07e0 : 0x001f;
        CHECK(std::any_of(pixels, pixels + 36, [expected](uint32_t pixel) {
            return static_cast<uint16_t>(pixel) == expected;
        }));
    }
}

void TestGlobalLightDirectionSign()
{
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    soft3d::SojVertices vertices;
    vertices.format = 3;
    vertices.strideBytes = 24;
    vertices.vertexCount = 3;
    vertices.dataByteSize = 72;
    const soft3d::Vec3 positions[] = {{0, 0, 0x30000}, {0x10000, 0, 0x30000},
                                      {0, 0x10000, 0x30000}};
    for (const soft3d::Vec3& position : positions) {
        Append32(vertices.data, static_cast<uint32_t>(position.x));
        Append32(vertices.data, static_cast<uint32_t>(position.y));
        Append32(vertices.data, static_cast<uint32_t>(position.z));
        Append32(vertices.data, 0);
        Append32(vertices.data, 0);
        Append32(vertices.data, soft3d::fixedOne);
    }
    soft3d::SojIndices indices;
    indices.data = {0, 0, 1, 0, 2, 0};
    renderer.SetGlobalLightDirection({0, 0, soft3d::fixedOne});
    renderer.SetLightingEnabled(true);
    renderer.DrawIndexed(vertices, indices, 4, 0, 1);
    CHECK(renderer.GetLightDirection().z == -soft3d::fixedOne);
    renderer.SetGlobalLightDirection({soft3d::fixedOne, 0, 0});
    renderer.DrawIndexed(vertices, indices, 4, 0, 1);
    CHECK(renderer.GetLightDirection().x == -soft3d::fixedOne);
    CHECK(renderer.GetLightDirection().z == 0);
    CHECK(renderer.GetDirectionalLightScale() == soft3d::fixedOne);
    renderer.SetDirectionalLightScale(0xb333);
    CHECK(renderer.GetDirectionalLightScale() == 0xb333);
}

void TestOffscreenSpanClipping()
{
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0x1111);
    renderer.GetRaster().SetFlatColor(0xf800);
    renderer.GetRaster().RasterizeTriangle(Vertex(-4, 1), Vertex(10, 1), Vertex(3, 8));
    CHECK(Pixel(renderer, 0, 0) == 0x1111);
    CHECK(Pixel(renderer, 1, 1) == 0x0010f800);
}

void TestEdgeOrderAfterSorting()
{
    Renderer renderer(6, 6);
    SetDepthProjection(renderer);
    renderer.Clear(0x1111);
    renderer.GetRaster().SetFlatColor(0xf800);
    renderer.GetRaster().RasterizeTriangle(Vertex(2, 5), Vertex(3, 0), Vertex(1, 5));
    CHECK(Pixel(renderer, 2, 3) == 0x0010f800);
    CHECK(Pixel(renderer, 3, 3) == 0x1111);
}

} // namespace

int main()
{
    try {
        TestCoverageAndDepth();
        TestDepthClampField();
        TestOffscreenSpanClipping();
        TestEdgeOrderAfterSorting();
        TestEdgeAdvanceSequence();
        TestFlatBlends();
        TestTextureKeyLightingAndDetail();
        TestClippedPolygonIntensityClamp();
        TestNativeAttributeDeltas();
        TestPositiveAreaNativePixels();
        TestSpecializedDepthComparison();
        TestHomogeneousVertexDepth();
        TestNativeRendererDefaults();
        TestRendererStatesAndEntryPoints();
        TestClippingAndCulling();
        TestVerticalScreenClipping();
        TestClipStageOrder();
        TestSelectedPathMatrix();
        TestNativeSelectorPixels();
        TestTextureEnableGate();
        TestGlobalLightDirectionSign();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "raster and renderer tests passed\n";
    return 0;
}
