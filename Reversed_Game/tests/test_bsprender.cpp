#include "TestTemporaryDirectory.hpp"
#include "platform/dummy/DummyVideoBackend.hpp"
#include "soft3d/Bsp.hpp"
#include "soft3d/GameEngine.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace soft3d {

struct BspRenderTestAccess {
    static void SubmitFace(Bsp& bsp, uint32_t index, uint32_t planeMask,
                           const BspPlane* facingPlane)
    {
        bsp.SubmitFace(index, planeMask, facingPlane);
    }

    static void ResetVisibility(Bsp& bsp)
    {
        bsp.visibleFaces.clear();
        bsp.visibleFacePlaneMasks.clear();
        bsp.visibleFaceFlags.assign(bsp.faces.size(), 0);
    }

    static void ConfigureSingleFace(Bsp& bsp, int16_t planeSide)
    {
        bsp.faces.assign(1, BspFace{});
        bsp.faces[0].planeSide = planeSide;
        bsp.planes.assign(1, BspPlane{});
        bsp.planes[0].type = 1;
        bsp.planes[0].distance = 0;
        ResetVisibility(bsp);
    }

    static void SetStoredPlaneType(Bsp& bsp, uint32_t type)
    {
        bsp.planes[0].type = type;
    }

    static void SetCameraDistance(Bsp& bsp, Fixed distance)
    {
        bsp.renderState.cameraPosition = {0, distance, 0};
    }

    static const std::vector<BspPlane>& ClipPlanes(const Bsp& bsp)
    {
        return bsp.renderState.clipPlanes;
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

void Append16(std::vector<uint8_t>& bytes, uint16_t value)
{
    bytes.push_back(static_cast<uint8_t>(value));
    bytes.push_back(static_cast<uint8_t>(value >> 8));
}

void Append32(std::vector<uint8_t>& bytes, uint32_t value)
{
    for (unsigned shift = 0; shift < 32; shift += 8) {
        bytes.push_back(static_cast<uint8_t>(value >> shift));
    }
}

void AppendFloat(std::vector<uint8_t>& bytes, float value)
{
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    Append32(bytes, bits);
}

void Write32(std::vector<uint8_t>& bytes, std::size_t offset, uint32_t value)
{
    for (unsigned shift = 0; shift < 32; shift += 8) {
        bytes.at(offset + shift / 8) = static_cast<uint8_t>(value >> shift);
    }
}

using Chunks = std::array<std::vector<uint8_t>, soft3d::sbpChunkCount>;

std::vector<uint8_t> MakeSbp(const Chunks& chunks)
{
    std::vector<uint8_t> bytes(soft3d::sbpHeaderBytes, 0);
    std::copy_n("S3D", 4, bytes.begin());
    const float version = 7.6f;
    std::memcpy(bytes.data() + 4, &version, 4);
    uint32_t offset = soft3d::sbpHeaderBytes;
    for (std::size_t index = 0; index < chunks.size(); ++index) {
        Write32(bytes, 0x20 + index * 8, offset);
        Write32(bytes, 0x24 + index * 8, static_cast<uint32_t>(chunks[index].size()));
        bytes.insert(bytes.end(), chunks[index].begin(), chunks[index].end());
        offset += static_cast<uint32_t>(chunks[index].size());
    }
    return bytes;
}

struct Entry {
    std::string name;
    std::vector<uint8_t> data;
};

std::vector<uint8_t> MakeArchive(const std::vector<Entry>& entries)
{
    std::vector<uint8_t> bytes;
    Append16(bytes, static_cast<uint16_t>(entries.size()));
    uint32_t offset = static_cast<uint32_t>(2 + entries.size() * soft3d::pakEntryBytes);
    for (const Entry& entry : entries) {
        std::array<char, soft3d::pakPathBytes> name{};
        std::copy(entry.name.begin(), entry.name.end(), name.begin());
        bytes.insert(bytes.end(), name.begin(), name.end());
        Append32(bytes, offset);
        offset += static_cast<uint32_t>(entry.data.size());
    }
    for (const Entry& entry : entries) {
        bytes.insert(bytes.end(), entry.data.begin(), entry.data.end());
    }
    return bytes;
}

class TempArchive {
public:
    explicit TempArchive(const std::vector<Entry>& entries)
        : directory("soft3d-bsp-render-tests")
        , path(directory.path / "archive.spk")
    {
        const std::vector<uint8_t> bytes = MakeArchive(entries);
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        output.write(reinterpret_cast<const char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size()));
        output.close();
        CHECK(output.good());
    }

    soft3d_test::TemporaryDirectory directory;
    std::filesystem::path path;
};

void AppendVertex(std::vector<uint8_t>& bytes, float x, float y, float z)
{
    AppendFloat(bytes, x);
    AppendFloat(bytes, y);
    AppendFloat(bytes, z);
}

std::vector<uint8_t> Record16(std::initializer_list<uint16_t> values)
{
    std::vector<uint8_t> bytes;
    for (const uint16_t value : values) {
        Append16(bytes, value);
    }
    return bytes;
}

std::vector<uint8_t> Record32(std::initializer_list<uint32_t> values)
{
    std::vector<uint8_t> bytes;
    for (const uint32_t value : values) {
        Append32(bytes, value);
    }
    return bytes;
}

std::vector<uint8_t> Plane(float x, float y, float z, float distance)
{
    std::vector<uint8_t> bytes;
    AppendFloat(bytes, x);
    AppendFloat(bytes, y);
    AppendFloat(bytes, z);
    AppendFloat(bytes, distance);
    Append32(bytes, 3);
    return bytes;
}

std::vector<uint8_t> PackedName(const std::string& text)
{
    const std::string alphabet = "abcdefghijklmnopqrstuvwxyz_1234";
    std::array<uint32_t, 4> packed{};
    std::size_t bit = 0;
    for (const char character : text) {
        packed[bit / 30] |= static_cast<uint32_t>(alphabet.find(character)) << (bit % 30);
        bit += 5;
    }
    packed[bit / 30] |= 0x1fU << (bit % 30);
    std::vector<uint8_t> bytes;
    for (const uint32_t value : packed) {
        Append32(bytes, value);
    }
    return bytes;
}

std::vector<uint8_t> MakeStx()
{
    std::vector<uint8_t> bytes;
    Append32(bytes, 0xffff4040);
    Append32(bytes, 2);
    Append32(bytes, 2);
    for (uint32_t index = 0; index < 2048; ++index) {
        Append16(bytes, static_cast<uint16_t>(index));
    }
    bytes.insert(bytes.end(), 16, 0);
    return bytes;
}

std::unique_ptr<soft3d::Texture> MakeBloodTexture()
{
    std::vector<uint8_t> bytes;
    Append32(bytes, 0x00004002);
    Append32(bytes, 2);
    Append32(bytes, 2);
    bytes.resize(bytes.size() + 128, 0);
    const uint16_t white = 0xffff;
    std::memcpy(bytes.data() + 12 + (32 + 15) * 2, &white, sizeof(white));
    bytes.insert(bytes.end(), {0, 1, 1, 1});
    auto texture = std::make_unique<soft3d::Texture>();
    CHECK(texture->ParseStx(bytes.data()) == soft3d::S3D_OK);
    return texture;
}

uint32_t HashLightmap(const std::vector<uint16_t>& pixels)
{
    uint32_t hash = 2166136261U;
    for (uint16_t pixel : pixels) {
        hash ^= pixel;
        hash *= 16777619U;
    }
    return hash;
}

Chunks OneFaceChunks()
{
    Chunks chunks;
    AppendVertex(chunks[soft3d::SbpVertices], 0, 0, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 1, 0, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 1, 1, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 0, 1, 2);
    // With faceEdges {0,1,2,3} and the reversed faceEdge <= 0 branch, this gives cycle 0->3->2->1->0.
    chunks[soft3d::SbpEdges] = Record16({3, 0, 3, 2, 2, 1, 1, 0});
    chunks[soft3d::SbpFaceEdges] = Record32({0, 1, 2, 3});
    chunks[soft3d::SbpPlanes] = Plane(0, 0, -1, 2);
    AppendFloat(chunks[soft3d::SbpTexInfo], 1);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    AppendFloat(chunks[soft3d::SbpTexInfo], 1);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    AppendFloat(chunks[soft3d::SbpTexInfo], 0);
    const std::vector<uint8_t> name = PackedName("tex");
    chunks[soft3d::SbpTexInfo].insert(chunks[soft3d::SbpTexInfo].end(), name.begin(), name.end());
    chunks[soft3d::SbpFaces] = Record16({0, 0, 0, 4, 0, 0, 0, 0});
    Append32(chunks[soft3d::SbpFaces], 0);
    chunks[soft3d::SbpFaces].insert(chunks[soft3d::SbpFaces].end(), {0, 0, 0, 0});
    chunks[soft3d::SbpVisFaces] = Record32({0});
    chunks[soft3d::SbpLightmapData] = {0, 0, 0, 0};
    chunks[soft3d::SbpLeaves].resize(32, 0);
    const std::vector<uint8_t> leaf = Record16({0, 0, 0, 1, 1, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0});
    chunks[soft3d::SbpLeaves].insert(chunks[soft3d::SbpLeaves].end(), leaf.begin(), leaf.end());
    chunks[soft3d::SbpNodes].resize(24, 0);
    Write32(chunks[soft3d::SbpNodes], 4, 0xffffffff);
    Write32(chunks[soft3d::SbpNodes], 6, 0xffffffff);
    Write32(chunks[soft3d::SbpNodes], 12, 0x00010002);
    Write32(chunks[soft3d::SbpNodes], 16, 0x00020001);
    Write32(chunks[soft3d::SbpNodes], 20, 0x00010000);
    chunks[soft3d::SbpPVS] = Record32({1, 8});
    chunks[soft3d::SbpPVS].push_back(1);
    return chunks;
}

Chunks OverlappingFacesChunks()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpVertices].clear();
    chunks[soft3d::SbpEdges].clear();
    chunks[soft3d::SbpFaceEdges].clear();
    chunks[soft3d::SbpPlanes].clear();
    chunks[soft3d::SbpFaces].clear();
    chunks[soft3d::SbpVisFaces].clear();
    chunks[soft3d::SbpLightmapData].clear();
    for (float z : {3.0f, 2.0f}) {
        AppendVertex(chunks[soft3d::SbpVertices], 0, 0, z);
        AppendVertex(chunks[soft3d::SbpVertices], 1, 0, z);
        AppendVertex(chunks[soft3d::SbpVertices], 1, 1, z);
        AppendVertex(chunks[soft3d::SbpVertices], 0, 1, z);
    }
    chunks[soft3d::SbpEdges] = Record16({
        0, 1, 1, 2, 2, 3, 3, 0,
        4, 5, 5, 6, 6, 7, 7, 4,
    });
    chunks[soft3d::SbpFaceEdges] = Record32({0, 1, 2, 3, 4, 5, 6, 7});
    chunks[soft3d::SbpPlanes] = Plane(0, 0, -1, 3);
    const std::vector<uint8_t> nearPlane = Plane(0, 0, -1, 2);
    chunks[soft3d::SbpPlanes].insert(chunks[soft3d::SbpPlanes].end(), nearPlane.begin(), nearPlane.end());
    for (uint32_t face = 0; face < 2; ++face) {
        const std::vector<uint8_t> record = Record16({
            static_cast<uint16_t>(face), static_cast<uint16_t>(face * 4), 0, 4, 0, 0, 0, 0,
        });
        chunks[soft3d::SbpFaces].insert(chunks[soft3d::SbpFaces].end(), record.begin(), record.end());
        Append32(chunks[soft3d::SbpFaces], face * 4);
        chunks[soft3d::SbpFaces].insert(chunks[soft3d::SbpFaces].end(), {0, 0, 0, 0});
    }
    chunks[soft3d::SbpVisFaces] = Record32({0, 1});
    Write32(chunks[soft3d::SbpLeaves], 32 + 18, 2);
    Write32(chunks[soft3d::SbpNodes], 16, 0x00030001);
    Write32(chunks[soft3d::SbpNodes], 20, 0x00020000);
    chunks[soft3d::SbpLightmapData] = {0, 0, 0, 0, 0xff, 0xff, 0xff, 0xff};
    return chunks;
}

Chunks UnmarkedNodeFaceChunks()
{
    Chunks chunks = OverlappingFacesChunks();
    chunks[soft3d::SbpVisFaces] = Record32({0});
    Write32(chunks[soft3d::SbpLeaves], 32 + 18, 1);
    return chunks;
}

Chunks OffscreenFaceChunks()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpVertices].clear();
    AppendVertex(chunks[soft3d::SbpVertices], 10, 0, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 11, 0, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 11, 1, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 10, 1, 2);
    Write32(chunks[soft3d::SbpNodes], 8, 10);
    Write32(chunks[soft3d::SbpNodes], 12, 0x000b0002);
    return chunks;
}

Chunks DifferentNodePlaneChunks()
{
    Chunks chunks = OneFaceChunks();
    const std::vector<uint8_t> rejectingNodePlane = Plane(1, 0, 0, -10);
    chunks[soft3d::SbpPlanes].insert(chunks[soft3d::SbpPlanes].end(),
        rejectingNodePlane.begin(), rejectingNodePlane.end());
    Write32(chunks[soft3d::SbpNodes], 0, 1);
    return chunks;
}

soft3d::BspRenderState RenderState(int width, int height)
{
    soft3d::BspRenderState state;
    soft3d::Camera camera(width, height, nullptr);
    state.projection = camera.GetProjection();
    state.screenScaleX = width << 15;
    state.screenScaleY = height << 15;
    state.screenCenterX = width << 15;
    state.screenCenterY = height << 15;
    state.inverseScreenScaleX = static_cast<soft3d::Fixed>(
        (static_cast<int64_t>(1) << 32) / state.screenScaleX);
    state.inverseScreenScaleY = static_cast<soft3d::Fixed>(
        (static_cast<int64_t>(1) << 32) / state.screenScaleY);
    return state;
}

void TestBloodSplat()
{
    const auto blend = [](soft3d::Fixed x, soft3d::Fixed y, bool flipU, bool flipV,
                          int32_t planeType = 3, const soft3d::Vec3* customStart = nullptr,
                          const soft3d::Vec3* customEnd = nullptr) {
        Chunks chunks = OneFaceChunks();
        Write32(chunks[soft3d::SbpPlanes], 16, static_cast<uint32_t>(planeType));
        TempArchive archive({
            {".\\common\\test.sbp", MakeSbp(chunks)},
            {".\\common\\tex.stx", MakeStx()},
        });
        soft3d::s3dResManager manager;
        CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
              soft3d::S3D_OK);
        soft3d::Renderer renderer(8, 8);
        soft3d::Bsp bsp(&renderer, &manager);
        CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) ==
              soft3d::S3D_OK);
        bsp.PrepareRender(RenderState(8, 8));
        auto texture = MakeBloodTexture();
        const soft3d::Vec3 start = customStart != nullptr ? *customStart
                                                          : soft3d::Vec3{x, y, 0x18000};
        const soft3d::Vec3 end = customEnd != nullptr ? *customEnd
                                                      : soft3d::Vec3{x, y, 0x28000};
        bsp.BlendLightmapSplat(texture.get(), start, end, flipU, flipV);
        return bsp.GetFaces()[0].lightmapPixels;
    };

    auto pixels = blend(0x80000, 0x80000, false, false);
    CHECK(pixels[7 * 16 + 7] == 0x001f);
    CHECK(pixels[7 * 16 + 8] == 0x7bfe);
    CHECK(pixels[8 * 16 + 7] == 0x7bfe);
    CHECK(pixels[8 * 16 + 8] == 0x7bfe);
    CHECK(pixels[0] == 0x001f);

    pixels = blend(0x80000, 0x80000, true, false);
    CHECK(pixels[7 * 16 + 7] == 0x7bfe);
    CHECK(pixels[7 * 16 + 8] == 0x001f);
    pixels = blend(0x80000, 0x80000, false, true);
    CHECK(pixels[7 * 16 + 7] == 0x7bfe);
    CHECK(pixels[8 * 16 + 7] == 0x001f);
    pixels = blend(0x80000, 0x80000, true, true);
    CHECK(pixels[8 * 16 + 8] == 0x001f);

    pixels = blend(0, 0, false, false);
    CHECK(pixels[0] == 0x7bfe);
    CHECK(std::all_of(pixels.begin() + 1, pixels.end(),
                      [](uint16_t color) { return color == 0x001f; }));
    pixels = blend(0x80000, 0x80000, false, false, 2);
    CHECK(std::all_of(pixels.begin(), pixels.end(),
                      [](uint16_t color) { return color == 0x001f; }));

    const soft3d::Vec3 reciprocalStart{0, 0, 0x2000};
    const soft3d::Vec3 reciprocalEnd{0, 0x1088a, 0x30000};
    pixels = blend(0, 0, false, false, 3, &reciprocalStart, &reciprocalEnd);
    CHECK(pixels[0] == 0x7bfe);
    CHECK(pixels[1] == 0x001f && pixels[16] == 0x001f);
}

void TestLightmapAndPVS()
{
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(OneFaceChunks())},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    renderer.Clear(0);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    soft3d::BspRenderState state = RenderState(8, 8);
    // Native angle=0x800 at aspect 1 gives diagonal 0x10000 (same Z row as angle=0x400).
    state.projection.values[0] = 0x10000;
    state.projection.values[5] = 0x10000;
    bsp.PrepareRender(state);
    CHECK(bsp.GetCurrentCluster() == 0);
    CHECK(bsp.GetDecompressedPVS() == std::vector<uint8_t>({1}));
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>({0}));
    const auto& lightmap = bsp.GetFaces()[0].lightmapPixels;
    CHECK(lightmap.size() == 256);
    CHECK(std::all_of(lightmap.begin(), lightmap.end(), [](uint16_t color) { return color == 31; }));
    bsp.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    // Native 0x104e14 emits spans (x=4,y=2,width=2) and (x=4,y=3,width=2).
    const std::array<int, 4> lightmapped = {20, 21, 28, 29};
    for (int index = 0; index < 8 * 8; ++index) {
        const bool covered = std::find(lightmapped.begin(), lightmapped.end(), index) != lightmapped.end();
        CHECK(pixels[index] == (covered ? 0x8000001f : 0x00010000));
    }
}

void TestLightmapInterpolationAndMissingData()
{
    const auto generate = [](const std::vector<uint8_t>& samples, bool missing) {
        Chunks chunks = OneFaceChunks();
        chunks[soft3d::SbpLightmapData] = samples;
        if (missing) {
            Write32(chunks[soft3d::SbpFaces], 16, 0xffffffffU);
        }
        TempArchive archive({
            {".\\common\\test.sbp", MakeSbp(chunks)},
            {".\\common\\tex.stx", MakeStx()},
        });
        soft3d::s3dResManager manager;
        CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
              soft3d::S3D_OK);
        soft3d::Renderer renderer(8, 8);
        soft3d::Bsp bsp(&renderer, &manager);
        CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
        bsp.PrepareRender(RenderState(8, 8));
        return bsp.GetFaces()[0].lightmapPixels;
    };

    const auto decreasing = generate({0, 255, 128, 255}, false);
    CHECK(HashLightmap(decreasing) == 0x94271669U);
    CHECK(decreasing[0] == 0x001f && decreasing[1] == 0x001d);
    CHECK(decreasing[15] == 0x0002 && decreasing[255] == 0x0001);
    const auto mixed = generate({255, 0, 128, 64}, false);
    CHECK(HashLightmap(mixed) == 0x998c39c0U);
    CHECK(mixed[0] == 0x0000 && mixed[15] == 0x001d);
    CHECK(mixed[128] == 0x0008 && mixed[255] == 0x0017);

    const auto noGlobalLightmap = generate({}, true);
    CHECK(noGlobalLightmap.size() == 256);
    CHECK(HashLightmap(noGlobalLightmap) == 0xe6a1d1c5U);
    CHECK(std::all_of(noGlobalLightmap.begin(), noGlobalLightmap.end(),
                      [](uint16_t color) { return color == 0; }));
    const auto noFaceLightmap = generate({0, 0, 0, 0}, true);
    CHECK(noFaceLightmap.size() == 256);
    CHECK(HashLightmap(noFaceLightmap) == 0x7f1ccac5U);
    CHECK(std::all_of(noFaceLightmap.begin(), noFaceLightmap.end(),
                      [](uint16_t color) { return color == 0x001f; }));
}

void TestLightmapStyleStopsAtZero()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpFaces][20] = 0;
    chunks[soft3d::SbpFaces][21] = 1;
    chunks[soft3d::SbpFaces][22] = 0;
    chunks[soft3d::SbpFaces][23] = 3;
    chunks[soft3d::SbpLightmapData] = {
        0x06, 0x06, 0x06, 0x06,
        0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff,
    };
    std::vector<uint8_t> styleBytes;
    for (int index = 0; index < 256; ++index) {
        styleBytes.insert(styleBytes.end(), {1, 0, 0xff});
    }
    TempArchive archive({
        {".\\common\\default.s3dsty", styleBytes},
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    soft3d::Bsp bsp(&renderer, &manager);
    const soft3d::result styleStatus = soft3d::LoadS3dStyleResource(
        &bsp, u".\\common\\default.s3dsty", manager.GetFilePak());
    CHECK(styleStatus == soft3d::S3D_OK);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    bsp.AdvanceLightStyles();
    bsp.PrepareRender(RenderState(8, 8));
    const auto& lightmap = bsp.GetFaces()[0].lightmapPixels;
    CHECK(lightmap.size() == 256);
    CHECK(std::all_of(lightmap.begin(), lightmap.end(), [](uint16_t color) { return color == 31; }));
}

void TestPVSLeafMarks()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpLeaves][32 + 12] = 1;
    chunks[soft3d::SbpPVS] = Record32({2, 12, 13});
    chunks[soft3d::SbpPVS].insert(chunks[soft3d::SbpPVS].end(), {3, 3});
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    bsp.PrepareRender(RenderState(8, 8));
    CHECK(bsp.GetCurrentCluster() == 1);
    CHECK(bsp.GetLeaves()[0].cluster == 0);
    CHECK(bsp.IsLeafVisible(0) && bsp.IsLeafVisible(1));
    CHECK(!bsp.IsLeafVisible(-1) && !bsp.IsLeafVisible(2));
}

void TestLightIntensitySampling()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpVertices].clear();
    AppendVertex(chunks[soft3d::SbpVertices], 0, 0, 0);
    AppendVertex(chunks[soft3d::SbpVertices], 1, 0, 0);
    AppendVertex(chunks[soft3d::SbpVertices], 1, 0, 1);
    AppendVertex(chunks[soft3d::SbpVertices], 0, 0, 1);
    Write32(chunks[soft3d::SbpPlanes], 12, 0);
    Write32(chunks[soft3d::SbpPlanes], 16, 1);
    Write32(chunks[soft3d::SbpTexInfo], 20, 0);
    Write32(chunks[soft3d::SbpTexInfo], 24, 0x3f800000);
    Write32(chunks[soft3d::SbpFaces], 16, 1);
    chunks[soft3d::SbpLightmapData].assign(64, 128);
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    CHECK(bsp.GetLightIntensity({0x8000, 0x10000, 0x8000}) == 0x8000);
}

void TestReciprocalDepthOcclusion()
{
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(OverlappingFacesChunks())},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    renderer.Clear(0);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    bsp.PrepareRender(RenderState(8, 8));
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>({0, 1}));
    bsp.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    const uint32_t center = pixels[3 * 8 + 4];
    CHECK(static_cast<uint16_t>(center) == 0);
    CHECK((center >> 16) > 0x7000);
}

void TestFaceVisibility()
{
    const auto check = [](const Chunks& chunks, const std::vector<uint32_t>& expected) {
        TempArchive archive({
            {".\\common\\test.sbp", MakeSbp(chunks)},
            {".\\common\\tex.stx", MakeStx()},
        });
        soft3d::s3dResManager manager;
        CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
              soft3d::S3D_OK);
        soft3d::Renderer renderer(8, 8);
        soft3d::Bsp bsp(&renderer, &manager);
        CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
        bsp.PrepareRender(RenderState(8, 8));
        CHECK(bsp.GetVisibleFaces() == expected);
    };
    check(UnmarkedNodeFaceChunks(), {0});
    check(OffscreenFaceChunks(), {});
    check(DifferentNodePlaneChunks(), {});

    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpVertices].clear();
    AppendVertex(chunks[soft3d::SbpVertices], -4, -4, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 4, -4, 2);
    AppendVertex(chunks[soft3d::SbpVertices], 4, 4, 2);
    AppendVertex(chunks[soft3d::SbpVertices], -4, 4, 2);
    chunks[soft3d::SbpEdges] = Record16({0, 0, 0, 1, 1, 2, 2, 3, 3, 0});
    chunks[soft3d::SbpFaceEdges] = Record32({1, 2, 3, 4});
    Write32(chunks[soft3d::SbpFaces], 8, 0x0000ffff);
    Write32(chunks[soft3d::SbpNodes], 8, 0xfffcfffc);
    Write32(chunks[soft3d::SbpNodes], 12, 0x00010004);
    Write32(chunks[soft3d::SbpNodes], 16, 0x00040004);
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(320, 240);
    renderer.Clear(0x1234);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    soft3d::Camera camera(320, 240, nullptr);
    soft3d::BspRenderState state;
    state.projection = camera.GetProjection();
    state.screenScaleX = camera.GetScreenScaleX();
    state.screenScaleY = camera.GetScreenScaleY();
    state.screenCenterX = 320 << 15;
    state.screenCenterY = 240 << 15;
    state.inverseScreenScaleX = camera.GetInverseScreenScaleX();
    state.inverseScreenScaleY = camera.GetInverseScreenScaleY();
    bsp.PrepareRender(state);
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>({0}));
}

void TestNativeSpanEdges()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpVertices].clear();
    AppendVertex(chunks[soft3d::SbpVertices], -1, -1, 1);
    AppendVertex(chunks[soft3d::SbpVertices], 1, -1, 1);
    AppendVertex(chunks[soft3d::SbpVertices], 1, 1, 1);
    AppendVertex(chunks[soft3d::SbpVertices], -1, 1, 1);
    chunks[soft3d::SbpEdges] = Record16({0, 0, 0, 1, 1, 2, 2, 3, 3, 0});
    chunks[soft3d::SbpFaceEdges] = Record32({1, 2, 3, 4});
    chunks[soft3d::SbpPlanes] = Plane(0, 0, -1, 1);
    Write32(chunks[soft3d::SbpFaces], 8, 0x0000ffff);
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) ==
          soft3d::S3D_OK);
    soft3d::Renderer renderer(320, 240);
    renderer.Clear(0x1234);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    bsp.PrepareRender(RenderState(320, 240));
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>({0}));
    bsp.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(
        renderer.GetCurrentTexture()->GetPixels());
    for (int index = 0; index < 320 * 240; ++index) {
        CHECK(pixels[index] == 0x00010000);
    }
}

void TestSingleAccumulationDepth()
{
    Chunks chunks = OneFaceChunks();
    chunks[soft3d::SbpPlanes] = Plane(29316.0f / 65536.0f, -13828.0f / 65536.0f,
                                      33746.0f / 65536.0f, -1.0f);
    chunks[soft3d::SbpFaces][10] = 0x00;
    chunks[soft3d::SbpFaces][11] = 0x08;
    TempArchive archive({
        {".\\common\\test.sbp", MakeSbp(chunks)},
        {".\\common\\tex.stx", MakeStx()},
    });
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, archive.path.u16string().c_str()) == soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    renderer.Clear(0);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"test.sbp", nullptr) == soft3d::S3D_OK);
    soft3d::BspRenderState state = RenderState(8, 8);
    state.worldToCamera.values[0] = 65090;
    state.worldToCamera.values[1] = 13489;
    state.worldToCamera.values[4] = 10199;
    state.worldToCamera.values[5] = 55725;
    bsp.PrepareRender(state);
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>({0}));
    bsp.Render();
    const uint32_t* pixels = reinterpret_cast<const uint32_t*>(renderer.GetCurrentTexture()->GetPixels());
    CHECK((pixels[2 * 8 + 7] >> 16) == 0xd799);
}

void TestRealStyleResource()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::s3dResManager manager;
    CHECK(soft3d::OpenGameResourceArchive(&manager, SOFT3D_TEST_ARCHIVE) == soft3d::S3D_OK);
    soft3d::Renderer renderer(8, 8);
    soft3d::Bsp bsp(&renderer, &manager);
    CHECK(soft3d::LoadS3dStyleResource(&bsp, u".\\common\\default.s3dsty",
                                       manager.GetFilePak()) == soft3d::S3D_OK);
    const auto& styles = bsp.GetLightStyles();
    CHECK(styles[0].frameCount == 1 && styles[0].frames == std::vector<uint8_t>({8}));
    CHECK(styles[1].frameCount == 203 && styles[1].frames.size() == 203);
    CHECK(styles[6].frameCount == 20);
    const std::array<uint8_t, 20> expected = {0, 1, 2, 1, 0, 1, 2, 3, 4, 5,
                                              6, 7, 8, 7, 6, 5, 4, 3, 2, 1};
    CHECK(std::equal(expected.begin(), expected.end(), styles[6].frames.begin()));
    bsp.AdvanceLightStyles();
    CHECK(bsp.GetLightStyles()[6].light == 0 && bsp.GetLightStyles()[6].position == 1);
    bsp.AdvanceLightStyles();
    CHECK(bsp.GetLightStyles()[6].light == 1 && bsp.GetLightStyles()[6].position == 2);
    bsp.AdvanceLightStyles();
    CHECK(bsp.GetLightStyles()[6].light == 2 && bsp.GetLightStyles()[6].position == 3);
    bsp.AdvanceLightStyles();
    CHECK(bsp.GetLightStyles()[6].light == 1 && bsp.GetLightStyles()[6].position == 4);
    for (int index = 4; index < 20; ++index) {
        bsp.AdvanceLightStyles();
    }
    CHECK(bsp.GetLightStyles()[6].light == 1 && bsp.GetLightStyles()[6].position == 0);
    bsp.AdvanceLightStyles();
    CHECK(bsp.GetLightStyles()[6].light == 0 && bsp.GetLightStyles()[6].position == 1);
    bsp.SetLightStyleEnabled(6, 0);
    CHECK(bsp.GetLightStyles()[6].light == 0);
#endif
}

void TestSubmitFaceDeadzone()
{
    soft3d::Renderer renderer(8, 8);
    soft3d::s3dResManager manager;
    soft3d::Bsp bsp(&renderer, &manager);
    const std::array<soft3d::Fixed, 7> distances = {
        -0x290, -0x28f, -0x28e, 0, 0x28e, 0x28f, 0x290,
    };
    for (const bool useFacingPlane : {false, true}) {
        for (const int16_t planeSide : {int16_t(0), int16_t(0x800), int16_t(1)}) {
            soft3d::BspRenderTestAccess::ConfigureSingleFace(bsp, planeSide);
            soft3d::BspPlane facing;
            facing.type = 1;
            facing.distance = 0;
            for (const soft3d::Fixed distance : distances) {
                soft3d::BspRenderTestAccess::ResetVisibility(bsp);
                soft3d::BspRenderTestAccess::SetCameraDistance(bsp, distance);
                soft3d::BspRenderTestAccess::SubmitFace(
                    bsp, 0, 0x1f, useFacingPlane ? &facing : nullptr);
                const bool visible = planeSide == 0
                    ? distance > 0x28f
                    : planeSide == 0x800 && distance < -0x28f;
                const std::vector<uint32_t> expected = visible
                    ? std::vector<uint32_t>{0} : std::vector<uint32_t>{};
                CHECK(bsp.GetVisibleFaces() == expected);
            }
        }
    }

    // Stored plane type 0 reads point.x (=0, deadzone); explicit facingPlane type 1 reads point.y (-0x290).
    soft3d::BspRenderTestAccess::ConfigureSingleFace(bsp, 0x800);
    soft3d::BspRenderTestAccess::SetStoredPlaneType(bsp, 0);
    soft3d::BspPlane nodePlane;
    nodePlane.type = 1;
    nodePlane.distance = 0;
    soft3d::BspRenderTestAccess::SetCameraDistance(bsp, -0x290);
    soft3d::BspRenderTestAccess::SubmitFace(bsp, 0, 0x1f, nullptr);
    CHECK(bsp.GetVisibleFaces().empty());
    soft3d::BspRenderTestAccess::ResetVisibility(bsp);
    soft3d::BspRenderTestAccess::SubmitFace(bsp, 0, 0x1f, &nodePlane);
    CHECK(bsp.GetVisibleFaces() == std::vector<uint32_t>{0});
}

void CheckNativeClipPlanes(const soft3d::BspRenderState& state,
                           const std::array<soft3d::BspPlane, 6>& expected)
{
    soft3d::Renderer renderer(8, 8);
    soft3d::s3dResManager manager;
    soft3d::Bsp bsp(&renderer, &manager);
    bsp.PrepareRender(state);
    const auto& actual = soft3d::BspRenderTestAccess::ClipPlanes(bsp);
    CHECK(actual.size() == expected.size());
    for (std::size_t index = 0; index < expected.size(); ++index) {
        CHECK(actual[index].normal.x == expected[index].normal.x);
        CHECK(actual[index].normal.y == expected[index].normal.y);
        CHECK(actual[index].normal.z == expected[index].normal.z);
        CHECK(actual[index].distance == expected[index].distance);
        CHECK(actual[index].type == 3);
    }
}

void TestNativeClipPlanes()
{
    {
        soft3d::BspRenderState state;
        state.worldToCamera.values = {
            -1569, -44288, -48302, 0, 0, 48327, -44290, 0,
            65532, -1060, -1156, 0, -8687708, 17900336, 19489050, 65536,
        };
        state.projection.values = {
            118667, 0, 0, 0, 0, 158223, 0, 0,
            0, 0, 66007, 65536, 0, 0, -66007, 0,
        };
        state.screenScaleX = 18183604;
        state.screenScaleY = 18986777;
        state.screenCenterX = 10485760;
        state.screenCenterY = 7864320;
        const std::array<soft3d::BspPlane, 6> expected = {{
            {{-24723, -21410, 56800}, 1816654, 3, 0},
            {{-21976, -21410, -57919}, 17025298, 3, 0},
            {{22427, -61581, 537}, -9077420, 3, 0},
            {{-59385, 27692, -1422}, 23989207, 3, 0},
            {{48306, 44281, 1249}, -10280177, 3, 0},
            {{-48305, -44293, -1157}, 19456955, 3, 0},
        }};
        CheckNativeClipPlanes(state, expected);
    }
    {
        soft3d::BspRenderState state;
        state.worldToCamera.values = {
            -1569, -44288, -48302, 0, 0, 48327, -44290, 0,
            65532, -1060, -1156, 0, -8556636, 17802032, 19554586, 65536,
        };
        // Native uses projection 100000/140000, not the screen ratios 125000/158333.
        state.projection.values = {
            100000, 0, 0, 0, 0, 140000, 0, 0,
            0, 0, 66007, 65536, 0, 0, -66007, 0,
        };
        state.screenScaleX = 20000000;
        state.screenScaleY = 19000000;
        state.screenCenterX = 10485760;
        state.screenCenterY = 7864320;
        const std::array<soft3d::BspPlane, 6> expected = {{
            {{-27787, -24276, 54172}, 3561632, 3, 0},
            {{-25162, -24276, -55440}, 17873936, 3, 0},
            {{19629, -62536, 470}, -7831207, 3, 0},
            {{-60579, 24986, -1451}, 24409160, 3, 0},
            {{48306, 44281, 1249}, -10345557, 3, 0},
            {{-48305, -44293, -1157}, 19522494, 3, 0},
        }};
        CheckNativeClipPlanes(state, expected);
    }
}

struct FactoryContext {
    soft3d::Bsp* bsp = nullptr;
    int submittedModels = 0;
};

soft3d::BspEntity* CreateEntity(soft3d::BspEntityRecord* record, void* opaque,
                                soft3d::BspEntityRecord*)
{
    auto* context = static_cast<FactoryContext*>(opaque);
    auto* entity = new soft3d::BspEntity;
    if (record->modelIndex >= 0) {
        entity->SetObject(context->bsp->GetModels()[record->modelIndex].object.get());
        ++context->submittedModels;
    }
    return entity;
}

uint32_t HashPixels(const uint32_t* pixels, std::size_t count)
{
    uint32_t hash = 2166136261U;
    for (std::size_t index = 0; index < count; ++index) {
        hash ^= pixels[index];
        hash *= 16777619U;
    }
    return hash;
}

void TestRealMenuRender()
{
#ifndef SOFT3D_SPK_ENGLISH_LAYOUT
    soft3d::EngineConfig config;
    auto backend = std::make_unique<soft3d::platform::DummyVideoBackend>();
    auto* dummy = backend.get();
    config.videoBackend = std::move(backend);
    soft3d::GameEngine engine(std::move(config));
    CHECK(soft3d::OpenGameResourceArchive(&engine.GetResourceManager(), SOFT3D_TEST_ARCHIVE) ==
          soft3d::S3D_OK);
    engine.Start();
    soft3d::Bsp bsp(&engine);
    FactoryContext context{&bsp, 0};
    bsp.SetEntityFactory(CreateEntity, &context);
    CHECK(soft3d::LoadS3dStyleResource(&bsp, u".\\common\\default.s3dsty",
                                       engine.GetResourceManager().GetFilePak()) == soft3d::S3D_OK);
    CHECK(soft3d::LoadSbpMapChunks(&bsp, u".\\common\\", u"menu.sbp", nullptr) == soft3d::S3D_OK);
    soft3d::BspRenderState state = RenderState(320, 240);
    state.cameraPosition = {-66 * 0x10000, -22 * 0x10000, -43 * 0x10000};
    state.worldToCamera.values[12] = 66 << 16;
    state.worldToCamera.values[13] = 22 << 16;
    state.worldToCamera.values[14] = 43 << 16;
    engine.GetRenderer().SetViewMatrix(state.worldToCamera);
    engine.GetRenderer().Clear(0);
    bsp.PrepareRender(state);
    CHECK(bsp.GetCurrentCluster() == 18);
    CHECK(bsp.GetDecompressedPVS() == std::vector<uint8_t>({1, 248, 47, 254, 31}));
    CHECK(bsp.GetVisibleFaces().size() == 68);
    CHECK(context.submittedModels == 5);
    const std::array<unsigned, 3> axisIndices = {2, 3, 1};
    for (const soft3d::BspModel& model : bsp.GetModels()) {
        const soft3d::Matrix4& modelMatrix = model.object->GetModelMatrix();
        for (unsigned column = 0; column < 3; ++column) {
            for (unsigned row = 0; row < 3; ++row) {
                CHECK(modelMatrix.values[column * 4 + row] ==
                      (&model.transform[axisIndices[column]].x)[row]);
            }
        }
        CHECK(modelMatrix.values[12] == model.transform[0].x);
        CHECK(modelMatrix.values[13] == model.transform[0].y);
        CHECK(modelMatrix.values[14] == model.transform[0].z);
        CHECK(model.object->GetWorldBounds().minimum.y !=
              model.object->GetPrimaryBounds().minimum.y);
    }
    bsp.SubmitVisibleEntities(engine.GetRenderQueues());
    CHECK(engine.GetRenderQueues().GetCount(3) == 3);
    bsp.Render();
    engine.GetRenderQueues().RenderSceneQueues();
    const uint32_t* frame = reinterpret_cast<const uint32_t*>(
        engine.GetRenderer().GetCurrentTexture()->GetPixels());
    const uint32_t frameHash = HashPixels(frame, 320 * 240);
    engine.GetRenderer().Present();
    CHECK(engine.GetVideo().Update());
    const uint32_t presentedHash = HashPixels(dummy->GetPresentedPixels().data(), 320 * 240);
    CHECK(dummy->GetPresentedPixels().size() == 320 * 240);
    CHECK(frameHash == 0xdf133232U);
    CHECK(presentedHash == 0x3dbc5b0dU);
#endif
}

} // namespace

int main()
{
    try {
        TestBloodSplat();
        TestLightmapAndPVS();
        TestLightmapInterpolationAndMissingData();
        TestLightmapStyleStopsAtZero();
        TestPVSLeafMarks();
        TestLightIntensitySampling();
        TestReciprocalDepthOcclusion();
        TestFaceVisibility();
        TestSubmitFaceDeadzone();
        TestNativeClipPlanes();
        TestNativeSpanEdges();
        TestSingleAccumulationDepth();
        TestRealStyleResource();
        TestRealMenuRender();
        std::cout << "BSP render tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
