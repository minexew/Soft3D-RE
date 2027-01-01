#include "TestTemporaryDirectory.hpp"
#include "soft3d/Font.hpp"
#include "soft3d/s3dFilePak.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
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
    for (size_t index = 0; index < 4; ++index) bytes.push_back(static_cast<uint8_t>(value >> (index * 8)));
}

std::vector<uint8_t> MakeSbnWithStrings(const std::vector<std::vector<uint32_t>>& strings)
{
    std::vector<uint8_t> bytes;
    Append32(bytes, 0);
    Append32(bytes, static_cast<uint32_t>(strings.size()));
    for (const auto& codes : strings) {
        Append32(bytes, static_cast<uint32_t>(codes.size()));
        for (uint32_t code : codes) Append32(bytes, code);
    }
    return bytes;
}

void CheckGlyphPixels(const soft3d::StringManager& manager, const std::vector<uint32_t>& pixels,
                      int32_t stride, uint32_t code, uint16_t color, int32_t left, int32_t top)
{
    const uint32_t width = manager.GetFont()->GetCharWidth(code);
    const uint32_t height = manager.GetFont()->GetCharHeight(code);
    const uint8_t* bitmap = manager.GetFont()->GetFontRes(code);
    for (uint32_t y = 0; y < height; ++y) {
        for (uint32_t x = 0; x < width; ++x) {
            const uint32_t bit = y * width + x;
            const uint32_t expected = ((bitmap[bit >> 3] >> (bit & 7)) & 1) != 0
                ? 0x7fff0000U | color
                : 0;
            CHECK(pixels[(top + static_cast<int32_t>(y)) * stride + left + x] == expected);
        }
    }
}

void TestRealFonts(soft3d::s3dFilePak& archive)
{
    soft3d::StringManager base;
    CHECK(base.LoadBaseFont(0, &archive) == soft3d::S3D_OK);
    CHECK(base.GetFont()->GetMaxHeight() == 17);
    CHECK(base.GetFont()->GetBaseCharCnt() == 64);
    CHECK(base.GetFont()->GetLocalCharCnt() == 0);
    CHECK(base.GetFont()->GetCharWidth(4) == 7);
    CHECK(base.GetFont()->GetCharHeight(4) == 15);
    CHECK(base.GetFont()->GetCharWidth(3) == 7);
    CHECK(base.GetFont()->GetCharWidth(30) == 7);

    soft3d::StringManager localized;
    CHECK(localized.LoadBaseFont(0, &archive) == soft3d::S3D_OK);
    CHECK(localized.LoadSbnFont(u".\\ui\\system.sbn", &archive) == soft3d::S3D_OK);
    CHECK(localized.GetFont()->GetLocalCharCnt() == 18);
    CHECK(localized.GetCount() == 581);
    const soft3d::VisString* english = localized.GetString(1);
    CHECK(english != nullptr && english->GetLength() == 7);
    const std::array<uint32_t, 7> englishCodes = {32, 18, 17, 9, 12, 21, 16};
    CHECK(std::equal(englishCodes.begin(), englishCodes.end(), english->GetBuffer()));
    CHECK(localized.GetString(0) == nullptr);
    CHECK(localized.GetString(30) != nullptr);
    CHECK(localized.GetString(30)->GetLength() == 0);
    CHECK(localized.GetString(582) == nullptr);

    CHECK(archive.Select(u".\\ui\\system.sbn") == soft3d::S3D_OK);
    archive.Seek(0, SEEK_END);
    const uint32_t size = archive.Tell();
    archive.Seek(0, SEEK_SET);
    std::vector<uint8_t> bytes(size);
    CHECK(archive.Read(bytes.data(), size) == soft3d::S3D_OK);
    const soft3d_test::TemporaryFile temporary("soft3d-font-test.sbn");
    const std::filesystem::path& path = temporary.path;
    {
        std::ofstream output(path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    }
    soft3d::StringManager fileBased;
    CHECK(fileBased.LoadBaseFont(0, &archive) == soft3d::S3D_OK);
    CHECK(fileBased.LoadSbnFontFromFile(path.u16string().c_str()) == soft3d::S3D_OK);
    CHECK(fileBased.GetFont()->GetLocalCharCnt() == 18);
    CHECK(fileBased.GetCount() == 581);
    CHECK(fileBased.GetString(1)->GetBuffer()[0] == 32);
    std::filesystem::remove(path);
}

void TestTextAndDrawing(soft3d::StringManager& manager)
{
    soft3d::VisString blank(3);
    CHECK(blank.GetLength() == 3);
    CHECK(blank.GetBuffer()[0] == 3 && blank.GetBuffer()[1] == 3 && blank.GetBuffer()[2] == 3);
    soft3d::VisString text(u"aZ09 -?");
    const std::array<uint32_t, 7> expected = {4, 55, 56, 65, 3, 66, 67};
    CHECK(text.GetLength() == expected.size());
    CHECK(std::equal(expected.begin(), expected.end(), text.GetBuffer()));
    CHECK(text.GetNextBlankIndex(0) == 4);
    CHECK(text.GetNextBlankIndex(4) == 1);
    text.Append(-12);
    CHECK(text.GetBuffer()[7] == 67);
    CHECK(text.GetBuffer()[8] == 57);
    CHECK(text.GetBuffer()[9] == 58);
    text.Clear();
    CHECK(text.GetLength() == 0);

    std::unique_ptr<soft3d::VisString> glyph(manager.NewString(u"a"));
    const uint32_t width = manager.GetFont()->GetCharWidth(4);
    const uint32_t height = manager.GetFont()->GetCharHeight(4);
    CHECK(manager.CountTextWidth(glyph.get()) == width);
    CHECK(manager.GetTextHeight() == 17);
    std::vector<uint32_t> target(32 * 32, 0);
    manager.SetRenderProperties(target.data(), 32, 32);
    manager.DrawString(glyph.get(), 0xf800, 0, soft3d::Point{2, 3});
    const uint8_t* bitmap = manager.GetFont()->GetFontRes(4);
    for (uint32_t y = 0; y < height; ++y) {
        for (uint32_t x = 0; x < width; ++x) {
            const uint32_t bit = y * width + x;
            const uint32_t expectedPixel = ((bitmap[bit >> 3] >> (bit & 7)) & 1) != 0
                ? 0x7fff0000U | 0xf800U
                : 0;
            CHECK(target[(y + 3) * 32 + x + 2] == expectedPixel);
        }
    }

    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(glyph.get(), 0x07e0, 2, soft3d::Point{10, 10});
    CHECK(std::any_of(target.begin(), target.end(), [](uint32_t pixel) { return pixel != 0; }));
    for (int y = 0; y < 32; ++y) {
        for (int x = 10; x < 32; ++x) {
            CHECK(target[y * 32 + x] == 0);
        }
    }

    const auto checkGlyph = [&manager](const std::vector<uint32_t>& pixels, uint32_t code,
                                       uint16_t color, int32_t left, int32_t top) {
        const uint32_t glyphWidth = manager.GetFont()->GetCharWidth(code);
        const uint32_t glyphHeight = manager.GetFont()->GetCharHeight(code);
        const uint8_t* glyphData = manager.GetFont()->GetFontRes(code);
        for (uint32_t y = 0; y < glyphHeight; ++y) {
            for (uint32_t x = 0; x < glyphWidth; ++x) {
                const uint32_t bit = y * glyphWidth + x;
                const uint32_t expectedPixel = ((glyphData[bit >> 3] >> (bit & 7)) & 1) != 0
                    ? 0x7fff0000U | color
                    : 0;
                CHECK(pixels[(top + static_cast<int32_t>(y)) * 32 + left + x] == expectedPixel);
            }
        }
    };

    soft3d::VisString wrapped(u"a Z");
    CHECK(manager.CountTextLines(&wrapped, 0, 14) == 2);
    const soft3d::Rect rect{0, 0, 14, 40};
    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(&wrapped, 0xf800, rect);
    checkGlyph(target, 4, 0xf800, 0, 0);
    checkGlyph(target, 55, 0xf800, 0, 17);

    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(&wrapped, 0x07e0, 2, rect);
    checkGlyph(target, 4, 0x07e0, 7, 0);

    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(&wrapped, 0x001f, 4, rect);
    checkGlyph(target, 55, 0x001f, 7, 17);

    const soft3d::Rect lineRect{0, 0, 70, 40};
    std::vector<uint32_t> ranged(32 * 32, 0);
    manager.SetRenderProperties(ranged.data(), 32, 32);
    manager.DrawStringRange(1, 0xf800, 0, 1, lineRect);
    std::fill(target.begin(), target.end(), 0);
    manager.SetRenderProperties(target.data(), 32, 32);
    manager.DrawString(manager.GetString(1), 0xf800, lineRect);
    CHECK(ranged == target);

    std::fill(ranged.begin(), ranged.end(), 0);
    manager.SetRenderProperties(ranged.data(), 32, 32);
    manager.DrawStringRange(1, 0xf800, 0, 0, lineRect);
    CHECK(std::all_of(ranged.begin(), ranged.end(), [](uint32_t pixel) { return pixel == 0; }));
}

void TestPointDrawing(soft3d::StringManager& manager)
{
    constexpr int32_t stride = 320;
    constexpr int32_t height = 32;
    std::vector<uint32_t> target(stride * height, 0);
    manager.SetRenderProperties(target.data(), stride, height);

    const soft3d::VisString* english = manager.GetString(1);
    CHECK(english != nullptr);
    const int32_t englishWidth = static_cast<int32_t>(manager.CountTextWidth(english));
    CHECK(englishWidth > 0);
    soft3d::Point indexed{20, 30};
    manager.DrawString(1, 0xf800, 0x41, indexed);
    CHECK(indexed.x == 20 + englishWidth);
    CHECK(indexed.y == 30 - static_cast<int32_t>(manager.GetTextHeight() >> 1));
    const std::vector<uint32_t> indexedPixels = target;

    std::fill(target.begin(), target.end(), 0);
    soft3d::Point textPoint{20, 30};
    manager.DrawString(english, 0xf800, 0x41, textPoint);
    CHECK(textPoint.x == indexed.x && textPoint.y == indexed.y);
    CHECK(target == indexedPixels);

    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(1, 0xf800, 0x41, soft3d::Point{20, 30});
    CHECK(target == indexedPixels);
    std::fill(target.begin(), target.end(), 0);
    manager.DrawString(english, 0xf800, 0x41, soft3d::Point{20, 30});
    CHECK(target == indexedPixels);

    const soft3d::VisString* prefix = manager.GetString(413);
    CHECK(prefix != nullptr);
    const int32_t prefixWidth = static_cast<int32_t>(manager.CountTextWidth(prefix));
    soft3d::Point chain{85, 120};
    manager.DrawString(413, 0, 0x41, chain);
    const int32_t previousEndX = 85 + prefixWidth;
    CHECK(chain.x == previousEndX);
    CHECK(chain.y == 120 - static_cast<int32_t>(manager.GetTextHeight() >> 1));
    chain.y = 120;
    soft3d::VisString number;
    number.Append(1);
    const int32_t numberWidth = static_cast<int32_t>(manager.CountTextWidth(&number));
    const int32_t nextOriginX = chain.x + 4 - (numberWidth >> 1);
    chain.x += 4;
    manager.DrawString(&number, 0, 0x44, chain);
    CHECK(chain.x == nextOriginX + numberWidth);
    CHECK(chain.y == 120 - static_cast<int32_t>(manager.GetTextHeight() >> 1));

    std::fill(target.begin(), target.end(), 0);
    manager.SetRenderProperties(target.data(), 32, height);
    soft3d::VisString twoLetters(u"aa");
    soft3d::Point clipped{30, 0};
    manager.DrawString(&twoLetters, 0, 0, clipped);
    CHECK(clipped.x == 30 + static_cast<int32_t>(manager.GetFont()->GetCharWidth(4)));
    CHECK(clipped.y == 0);

    const std::vector<std::vector<uint32_t>> strings = {
        {4, 1, 0x00ff00, 4, 1, 0x0000ff, 4, 2, 4, 2, 4},
        {4, 3, 0, 4},
        {4, 1},
    };
    const auto sbn = MakeSbnWithStrings(strings);
    CHECK(manager.ParseSbnFont(sbn.data(), sbn.size()) == soft3d::S3D_OK);
    CHECK(manager.GetCount() == strings.size());

    std::fill(target.begin(), target.end(), 0);
    manager.SetRenderProperties(target.data(), 64, height);
    soft3d::Point colorPoint{0, 0};
    manager.DrawString(1, 0xf800, 0, colorPoint);
    const int32_t glyphWidth = static_cast<int32_t>(manager.GetFont()->GetCharWidth(4));
    CHECK(colorPoint.x == glyphWidth * 5 && colorPoint.y == 0);
    static constexpr uint16_t expectedColors[] = {0xf800, 0x07e0, 0x001f, 0x07e0, 0x07e0};
    for (int32_t index = 0; index < 5; ++index) {
        CheckGlyphPixels(manager, target, 64, 4, expectedColors[index], index * glyphWidth, 0);
    }

    std::fill(target.begin(), target.end(), 0);
    soft3d::Point controls{1, 2};
    manager.DrawString(2, 0xf800, 0, controls);
    CHECK(controls.x == 1 + glyphWidth * 2 + static_cast<int32_t>(manager.GetFont()->GetCharWidth(3)));
    CHECK(controls.y == 2);
    CheckGlyphPixels(manager, target, 64, 4, 0xf800, 1, 2);
    CheckGlyphPixels(manager, target, 64, 4, 0xf800,
                     1 + glyphWidth + static_cast<int32_t>(manager.GetFont()->GetCharWidth(3)), 2);
    size_t glyphBits = 0;
    const uint8_t* bitmap = manager.GetFont()->GetFontRes(4);
    const uint32_t glyphHeight = manager.GetFont()->GetCharHeight(4);
    for (uint32_t bit = 0; bit < static_cast<uint32_t>(glyphWidth) * glyphHeight; ++bit) {
        glyphBits += (bitmap[bit >> 3] >> (bit & 7)) & 1;
    }
    CHECK(std::count_if(target.begin(), target.end(), [](uint32_t pixel) { return pixel != 0; }) ==
          static_cast<int32_t>(glyphBits * 2));

    std::fill(target.begin(), target.end(), 0);
    soft3d::Point trailingColor{0, 0};
    manager.DrawString(3, 0xf800, 0, trailingColor);
    CHECK(trailingColor.x == glyphWidth && trailingColor.y == 0);
    CheckGlyphPixels(manager, target, 64, 4, 0xf800, 0, 0);
}

} // namespace

int main()
{
    try {
        soft3d::s3dFilePak archive;
        CHECK(archive.Open(SOFT3D_TEST_ARCHIVE, 0) == soft3d::S3D_OK);
        TestRealFonts(archive);
        soft3d::StringManager manager;
        CHECK(manager.LoadBaseFont(0, &archive) == soft3d::S3D_OK);
        CHECK(manager.LoadSbnFont(u".\\ui\\system.sbn", &archive) == soft3d::S3D_OK);
        TestTextAndDrawing(manager);
        TestPointDrawing(manager);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "font and string tests passed\n";
    return 0;
}
