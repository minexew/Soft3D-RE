#include "soft3d/Font.hpp"

#include "soft3d/s3dFilePak.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace soft3d {
namespace {

bool Read32(const uint8_t*& input, size_t& remaining, uint32_t& value)
{
    if (remaining < 4) {
        return false;
    }
    std::memcpy(&value, input, sizeof(value));
    input += 4;
    remaining -= 4;
    return true;
}

uint16_t PackColor(uint32_t rgb)
{
    return static_cast<uint16_t>(((rgb >> 16) & 0xf8) << 8) |
           static_cast<uint16_t>(((rgb >> 8) & 0xfc) << 3) |
           static_cast<uint16_t>((rgb & 0xff) >> 3);
}

result ReadArchiveEntry(s3dFilePak* filePak, const char16_t* entryName,
                        std::vector<uint8_t>& data)
{
    if (filePak == nullptr || filePak->Select(entryName) != S3D_OK) {
        return S3D_FILE;
    }
    filePak->Seek(0, SEEK_END);
    const int bytes = filePak->Tell();
    if (bytes == S3D_EOF) {
        return S3D_FILE;
    }
    data.resize(static_cast<size_t>(bytes));
    filePak->Seek(0, SEEK_SET);
    filePak->Read(data.data(), bytes);
    return S3D_OK;
}

} // namespace

VisString::VisString(uint32_t length)
    : codes(length, 3)
{
}

VisString::VisString(const char16_t* text)
{
    Append(text);
}

void VisString::Clear()
{
    codes.clear();
}

uint32_t VisString::GetLength() const
{
    return static_cast<uint32_t>(codes.size());
}

const uint32_t* VisString::GetBuffer() const
{
    return codes.data();
}

void VisString::Append(const char16_t* text)
{
    if (text == nullptr) {
        return;
    }
    while (*text != u'\0') {
        const uint16_t character = static_cast<uint16_t>(*text++);
        uint32_t code = 3;
        if (character >= u'a' && character <= u'z') {
            code = character - 0x5d;
        } else if (character >= u'A' && character <= u'Z') {
            code = character - 0x23;
        } else if (character >= u'0' && character <= u'9') {
            code = character + 8;
        } else if (character == u'-') {
            code = 0x42;
        } else if (character >= u'.') {
            code = 0x43;
        }
        codes.push_back(code);
    }
}

void VisString::Append(int32_t number)
{
    uint32_t magnitude = number < 0 ? static_cast<uint32_t>(-static_cast<int64_t>(number))
                                    : static_cast<uint32_t>(number);
    if (number < 0) {
        codes.push_back(0x43);
    }
    std::string digits = std::to_string(magnitude);
    for (char digit : digits) {
        codes.push_back(static_cast<uint32_t>(digit - '0') + 0x38);
    }
}

int32_t VisString::GetNextBlankIndex(int32_t start) const
{
    if (start < 0 || static_cast<size_t>(start) >= codes.size()) {
        return 0;
    }
    for (size_t index = static_cast<size_t>(start); index < codes.size(); ++index) {
        if (codes[index] == 3 || codes[index] == 0) {
            return index == static_cast<size_t>(start)
                ? 1
                : static_cast<int32_t>(index - static_cast<size_t>(start));
        }
    }
    return static_cast<int32_t>(codes.size() - static_cast<size_t>(start));
}

void VisString::SetString(const uint32_t* input, uint32_t length)
{
    codes.assign(input, input + length);
}

Font::Font(uint32_t value)
    : language(value)
{
}

result Font::ParseGlyphRecords(const uint8_t*& input, size_t& remaining,
                               uint32_t count, bool base)
{
    if (count > 0xffff) {
        return S3D_FORMAT;
    }
    std::vector<Glyph> glyphs(count);
    for (uint32_t index = 0; index < count; ++index) {
        uint32_t dataSize;
        if (!Read32(input, remaining, glyphs[index].width) ||
            !Read32(input, remaining, glyphs[index].height) ||
            !Read32(input, remaining, dataSize) || remaining < dataSize) {
            return S3D_FORMAT;
        }
        glyphs[index].data.assign(input, input + dataSize);
        input += dataSize;
        remaining -= dataSize;
        const size_t originalAdvance = dataSize & ~size_t(3);
        if (originalAdvance < dataSize) {
            if (remaining < dataSize - originalAdvance) {
                return S3D_FORMAT;
            }
            input -= dataSize - originalAdvance;
            remaining += dataSize - originalAdvance;
        }
    }
    if (base) {
        baseCount = static_cast<uint16_t>(count);
        baseGlyphs = std::move(glyphs);
    } else {
        localCount = static_cast<uint16_t>(count);
        localGlyphs = std::move(glyphs);
    }
    return S3D_OK;
}

result Font::ParseBaseFont(const void* data, size_t size)
{
    const uint8_t* input = static_cast<const uint8_t*>(data);
    size_t remaining = size;
    uint32_t count;
    if (!Read32(input, remaining, maxHeight) || !Read32(input, remaining, count)) {
        return S3D_FORMAT;
    }
    if (language != 2) {
        maxHeight += 2;
    }
    return ParseGlyphRecords(input, remaining, count, true);
}

result Font::ParseLocalFont(const void* data, size_t size)
{
    const uint8_t* input = static_cast<const uint8_t*>(data);
    size_t remaining = size;
    return ParseLocalFont(input, remaining);
}

result Font::ParseLocalFont(const uint8_t*& input, size_t& remaining)
{
    uint32_t count;
    if (!Read32(input, remaining, count)) {
        return S3D_FORMAT;
    }
    return ParseGlyphRecords(input, remaining, count, false);
}

void Font::ClearLocal()
{
    localGlyphs.clear();
    localCount = 0;
}

uint32_t Font::GetMaxHeight() const { return maxHeight; }
uint16_t Font::GetBaseCharCnt() const { return baseCount; }
uint16_t Font::GetLocalCharCnt() const { return localCount; }

const Font::Glyph* Font::GetGlyph(uint32_t code) const
{
    if (code < 4) {
        return nullptr;
    }
    const uint32_t index = code - 4;
    if (index < baseCount) {
        return &baseGlyphs[index];
    }
    const uint32_t localIndex = index - baseCount;
    return localIndex < localCount ? &localGlyphs[localIndex] : nullptr;
}

uint32_t Font::GetCharHeight(uint32_t code) const
{
    if (code == 3) {
        return baseGlyphs.empty() ? 0 : baseGlyphs.front().height;
    }
    const Glyph* glyph = GetGlyph(code);
    return glyph != nullptr ? glyph->height : 0;
}

uint32_t Font::GetCharWidth(uint32_t code) const
{
    if (code == 3) {
        return baseGlyphs.size() > 3 ? baseGlyphs[3].width : 0;
    }
    const Glyph* glyph = GetGlyph(code);
    return glyph != nullptr ? glyph->width : 0;
}

int32_t Font::CountCodesOnWidth(const VisString& text, uint32_t start, uint32_t maxWidth) const
{
    const uint32_t length = text.GetLength();
    if (start >= length) {
        return 0;
    }
    const uint32_t* codes = text.GetBuffer();
    uint32_t position = start;
    if (language == 2) {
        uint32_t width = 0;
        int32_t wordLength = 0;
        while (width < maxWidth && position < text.GetLength()) {
            wordLength = text.GetNextBlankIndex(static_cast<int32_t>(position));
            for (uint32_t index = position; index < position + static_cast<uint32_t>(wordLength);
                 ++index) {
                if (codes[index] == 1) {
                    ++index;
                } else if (codes[index] != 2) {
                    if (codes[index] == 0) {
                        return static_cast<int32_t>(position - start) + 1;
                    }
                    width += GetCharWidth(codes[index]);
                }
            }
            position += static_cast<uint32_t>(wordLength);
        }
        if (maxWidth < width) {
            position -= static_cast<uint32_t>(wordLength);
        }
        return static_cast<int32_t>(position - start);
    }
    uint32_t width = 0;
    while (width < maxWidth && position < text.GetLength()) {
        if (codes[position] == 1) {
            position += 2;
        } else if (codes[position] == 2) {
            ++position;
        } else {
            if (codes[position] == 0) {
                return static_cast<int32_t>(position - start) + 1;
            }
            width += GetCharWidth(codes[position++]);
        }
    }
    return static_cast<int32_t>(position - start) - 1;
}

uint32_t Font::CountTextWidthRange(const VisString& text, uint32_t start, uint32_t end) const
{
    if (start >= text.GetLength()) {
        return 0;
    }
    const uint32_t limit = std::min(end, text.GetLength());
    const uint32_t* codes = text.GetBuffer();
    uint32_t width = 0;
    for (uint32_t position = start; position < limit;) {
        if (codes[position] == 1) {
            position += 2;
        } else {
            width += GetCharWidth(codes[position++]);
        }
    }
    return width;
}

uint32_t Font::CountLines(const VisString& text, uint32_t start, uint32_t maxWidth) const
{
    if (start >= text.GetLength()) {
        return 0;
    }
    uint32_t lines = 0;
    uint32_t position = start;
    while (position < text.GetLength()) {
        const int32_t count = CountCodesOnWidth(text, position, maxWidth);
        if (count == 0) {
            break;
        }
        position += static_cast<uint32_t>(count);
        ++lines;
    }
    return lines;
}

const uint8_t* Font::GetFontRes(uint32_t code) const
{
    const Glyph* glyph = GetGlyph(code);
    return glyph != nullptr ? glyph->data.data() : nullptr;
}

result StringManager::LoadBaseFont(uint32_t value, s3dFilePak* filePak)
{
    language = value;
    font = std::make_unique<Font>(language);
    font->SetEngine(engine);
    std::vector<uint8_t> data;
    const result status = ReadArchiveEntry(
        filePak, language == 2 ? u".\\uien\\basefont.sbn" : u".\\ui\\basefont.sbn", data);
    return status == S3D_OK ? font->ParseBaseFont(data.data(), data.size()) : status;
}

result StringManager::LoadSbnFont(const char16_t* entryName, s3dFilePak* filePak)
{
    if (font == nullptr) {
        return S3D_STATE;
    }
    std::vector<uint8_t> data;
    const result status = ReadArchiveEntry(filePak, entryName, data);
    return status == S3D_OK ? ParseSbnFont(data.data(), data.size()) : status;
}

result StringManager::LoadSbnFontFromFile(const char16_t* path)
{
    if (font == nullptr) {
        return S3D_STATE;
    }
    if (!io.Open(path, u"rb")) {
        return S3D_FILE;
    }
    io.Seek(0, SEEK_END);
    const uint32_t bytes = io.Tell();
    if (bytes == static_cast<uint32_t>(S3D_EOF)) {
        io.Close();
        return S3D_FILE;
    }
    std::vector<uint8_t> data(bytes);
    io.Seek(0, SEEK_SET);
    const uint32_t read = data.empty() ? 0 : io.Read(data.data(), bytes);
    io.Close();
    if (read != bytes) {
        return S3D_FILE;
    }
    return ParseSbnFont(data.data(), data.size());
}

result StringManager::ParseSbnFont(const void* data, size_t size)
{
    if (font == nullptr) {
        return S3D_STATE;
    }
    const uint8_t* input = static_cast<const uint8_t*>(data);
    size_t remaining = size;
    result status = font->ParseLocalFont(input, remaining);
    if (status != S3D_OK) {
        return status;
    }
    uint32_t count;
    if (!Read32(input, remaining, count)) {
        return S3D_FORMAT;
    }
    strings.clear();
    strings.reserve(count);
    for (uint32_t index = 0; index < count; ++index) {
        uint32_t length;
        if (!Read32(input, remaining, length) || remaining / 4 < length) {
            return S3D_FORMAT;
        }
        auto text = std::make_unique<VisString>();
        text->SetString(reinterpret_cast<const uint32_t*>(input), length);
        strings.push_back(std::move(text));
        input += static_cast<size_t>(length) * 4;
        remaining -= static_cast<size_t>(length) * 4;
    }
    return S3D_OK;
}

void StringManager::Clear()
{
    strings.clear();
    if (font != nullptr) {
        font->ClearLocal();
    }
}

void StringManager::SetRenderProperties(uint32_t* renderTarget, int32_t width, int32_t height)
{
    target = renderTarget;
    targetWidth = width;
    targetHeight = height;
    transformed = false;
}

void StringManager::SetUiTransform(const UiTransform& transform)
{
    uiTransform = transform;
    transformed = !transform.IsIdentity();
    // Layout (wrapping/clipping) keeps using the virtual canvas size.
    targetWidth = transform.virtualWidth;
    targetHeight = transform.virtualHeight;
}

uint32_t StringManager::GetCount() const
{
    return static_cast<uint32_t>(strings.size());
}

VisString* StringManager::GetString(uint32_t index) const
{
    if (index == 0 || index > strings.size()) {
        return nullptr;
    }
    return strings[index - 1].get();
}

VisString* StringManager::NewString(const char16_t* text) const
{
    return new VisString(text);
}

VisString* StringManager::NewString(uint32_t length) const
{
    return new VisString(length);
}

uint32_t StringManager::CountTextWidth(const VisString* text, uint32_t start) const
{
    if (font == nullptr || text == nullptr || start >= text->GetLength()) {
        return 0;
    }
    const uint32_t* codes = text->GetBuffer();
    uint32_t width = 0;
    for (uint32_t index = start; index < text->GetLength(); ++index) {
        if (codes[index] == 1) {
            ++index;
        } else {
            width += font->GetCharWidth(codes[index]);
        }
    }
    return width;
}

uint32_t StringManager::CountTextLines(const VisString* text, uint32_t start,
                                       uint32_t maxWidth) const
{
    return font != nullptr && text != nullptr ? font->CountLines(*text, start, maxWidth) : 0;
}

uint32_t StringManager::GetTextHeight() const
{
    return font != nullptr ? font->GetMaxHeight() : 0;
}

void StringManager::ApplyAnchor(uint32_t anchor, const VisString* text, Point& point) const
{
    if (text == nullptr) {
        return;
    }
    uint32_t start = 0;
    const uint32_t* codes = text->GetBuffer();
    while (start < text->GetLength() && codes[start] == 3) {
        ++start;
    }
    if ((anchor & 4) != 0) {
        point.x -= static_cast<int32_t>(CountTextWidth(text, start) >> 1);
    } else if ((anchor & 2) != 0) {
        point.x -= static_cast<int32_t>(CountTextWidth(text, start));
    }
    if ((anchor & 0x40) != 0) {
        point.y -= static_cast<int32_t>(GetTextHeight() >> 1);
    } else if ((anchor & 0x20) != 0) {
        point.y -= static_cast<int32_t>(GetTextHeight());
    }
}

void StringManager::DrawString(uint32_t index, uint16_t color, uint32_t anchor, Point point) const
{
    DrawString(GetString(index), color, anchor, point);
}

void StringManager::DrawString(const VisString* text, uint16_t color, uint32_t anchor,
                               Point point) const
{
    if (font == nullptr || text == nullptr || text->GetLength() == 0) {
        return;
    }
    ApplyAnchor(anchor, text, point);
    const uint16_t originalColor = color;
    const uint32_t* codes = text->GetBuffer();
    for (uint32_t index = 0; index < text->GetLength(); ++index) {
        const uint32_t code = codes[index];
        if (code == 1 && index + 1 < text->GetLength()) {
            color = PackColor(codes[++index]);
        } else if (code == 2) {
            color = originalColor;
        } else {
            DrawChar(code, color, point);
            point.x += static_cast<int32_t>(font->GetCharWidth(code));
            if (point.x > targetWidth) {
                return;
            }
        }
    }
}

void StringManager::ApplyRectAnchor(uint32_t anchor, const VisString* text, uint32_t start,
                                    Point& point, Rect rect) const
{
    if (text == nullptr || (anchor & 6) == 0) {
        return;
    }
    const int32_t count = font->CountCodesOnWidth(*text, start,
                                                  static_cast<uint32_t>(rect.right - rect.left));
    const uint32_t width = font->CountTextWidthRange(*text, start,
                                                     static_cast<uint32_t>(count) + start);
    if ((anchor & 4) != 0) {
        point.x = rect.left + ((rect.right - rect.left) >> 1) - static_cast<int32_t>(width >> 1);
    } else {
        point.x = rect.right - static_cast<int32_t>(width);
    }
}

void StringManager::DrawString(uint32_t index, uint16_t color, Rect rect) const
{
    DrawString(GetString(index), color, rect);
}

void StringManager::DrawString(const VisString* text, uint16_t color, Rect rect) const
{
    DrawString(text, color, 0, rect);
}

void StringManager::DrawString(uint32_t index, uint16_t color, uint32_t anchor, Rect rect) const
{
    DrawString(GetString(index), color, anchor, rect);
}

void StringManager::DrawString(const VisString* text, uint16_t color, uint32_t anchor,
                               Rect rect) const
{
    if (font == nullptr || text == nullptr || text->GetLength() == 0) {
        return;
    }
    const uint32_t* codes = text->GetBuffer();
    Point point{rect.left, rect.top};
    uint32_t position = 0;
    uint16_t savedColor = color;
    if (language == 2) {
        while (position < text->GetLength()) {
            while (codes[position] != 3) {
                ApplyRectAnchor(anchor, text, position, point, rect);
                int32_t count = font->CountCodesOnWidth(
                    *text, position, static_cast<uint32_t>(rect.right - rect.left));
                while (--count != -1) {
                    if (position >= text->GetLength()) {
                        return;
                    }
                    const uint32_t code = codes[position];
                    if (code < 4) {
                        if (code == 0) {
                            ++position;
                            if (position >= text->GetLength()) {
                                return;
                            }
                            break;
                        }
                        if (code == 1) {
                            ++position;
                            if (position >= text->GetLength()) {
                                return;
                            }
                            savedColor = color;
                            color = PackColor(codes[position++]);
                            --count;
                        } else if (code == 2) {
                            color = savedColor;
                            ++position;
                        } else {
                            point.x += static_cast<int32_t>(font->GetCharWidth(code));
                            ++position;
                        }
                    } else {
                        DrawChar(code, color, point);
                        point.x += static_cast<int32_t>(font->GetCharWidth(code));
                        ++position;
                    }
                }
                point.x = rect.left;
                point.y += static_cast<int32_t>(font->GetMaxHeight());
                if (rect.bottom < point.y || position >= text->GetLength()) {
                    return;
                }
            }
            ++position;
        }
        return;
    }
    while (position < text->GetLength()) {
        while (codes[position] != 3) {
            ApplyRectAnchor(anchor, text, position, point, rect);
            while (position < text->GetLength() &&
                   static_cast<int32_t>(font->GetCharWidth(codes[position])) + point.x <= rect.right) {
                const uint32_t code = codes[position];
                if (code < 4) {
                    if (code == 0) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        break;
                    }
                    if (code == 1) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        savedColor = color;
                        color = PackColor(codes[position++]);
                    } else if (code == 2) {
                        color = savedColor;
                        ++position;
                    } else {
                        point.x += static_cast<int32_t>(font->GetCharWidth(code));
                        ++position;
                    }
                } else {
                    DrawChar(code, color, point);
                    point.x += static_cast<int32_t>(font->GetCharWidth(code));
                    ++position;
                }
            }
            point.x = rect.left;
            point.y += static_cast<int32_t>(font->GetMaxHeight());
            if (rect.bottom < point.y || position >= text->GetLength()) {
                return;
            }
        }
        ++position;
    }
}

void StringManager::DrawStringRange(uint32_t index, uint16_t color, uint32_t startLine,
                                    int32_t endLine, Rect rect) const
{
    const VisString* text = GetString(index);
    if (font == nullptr || text == nullptr || text->GetLength() == 0 ||
        (endLine >= 0 && startLine >= static_cast<uint32_t>(endLine))) {
        return;
    }
    const uint32_t* codes = text->GetBuffer();
    uint32_t position = 0;
    const uint32_t lineWidth = static_cast<uint32_t>(rect.right - rect.left);
    for (uint32_t line = 0; line < startLine; ++line) {
        const int32_t count = font->CountCodesOnWidth(*text, position, lineWidth);
        position += static_cast<uint32_t>(count);
        if (position >= text->GetLength()) {
            return;
        }
    }
    int32_t remaining = endLine - static_cast<int32_t>(startLine) + 1;
    Point point{rect.left, rect.top};
    uint16_t savedColor = color;
    if (language == 2) {
        while (remaining > 0 && position < text->GetLength()) {
            while (codes[position] == 3) {
                if (++position >= text->GetLength()) {
                    return;
                }
            }
            int32_t count = font->CountCodesOnWidth(*text, position, lineWidth);
            while (--count != -1) {
                if (position >= text->GetLength()) {
                    return;
                }
                const uint32_t code = codes[position];
                if (code < 4) {
                    if (code == 0) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        break;
                    }
                    if (code == 1) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        savedColor = color;
                        color = PackColor(codes[position++]);
                        --count;
                    } else if (code == 2) {
                        color = savedColor;
                        ++position;
                    } else {
                        point.x += static_cast<int32_t>(font->GetCharWidth(code));
                        ++position;
                    }
                } else {
                    DrawChar(code, color, point);
                    point.x += static_cast<int32_t>(font->GetCharWidth(code));
                    ++position;
                }
            }
            --remaining;
            point.x = rect.left;
            point.y += static_cast<int32_t>(font->GetMaxHeight());
            if (rect.bottom <= point.y || position >= text->GetLength()) {
                return;
            }
        }
        return;
    }
    while (position < text->GetLength()) {
        while (codes[position] != 3) {
            while (position < text->GetLength() &&
                   static_cast<int32_t>(font->GetCharWidth(codes[position])) + point.x <= rect.right) {
                const uint32_t code = codes[position];
                if (code < 4) {
                    if (code == 0) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        break;
                    }
                    if (code == 1) {
                        ++position;
                        if (position >= text->GetLength()) {
                            return;
                        }
                        savedColor = color;
                        color = PackColor(codes[position++]);
                    } else if (code == 2) {
                        color = savedColor;
                        ++position;
                    } else {
                        point.x += static_cast<int32_t>(font->GetCharWidth(code));
                        ++position;
                    }
                } else {
                    DrawChar(code, color, point);
                    point.x += static_cast<int32_t>(font->GetCharWidth(code));
                    ++position;
                }
            }
            point.x = rect.left;
            point.y += static_cast<int32_t>(font->GetMaxHeight());
            if (rect.bottom <= point.y || position >= text->GetLength()) {
                return;
            }
        }
        ++position;
    }
}

void StringManager::DrawChar(uint32_t code, uint16_t color, Point point) const
{
    if (code <= 3 || font == nullptr || target == nullptr) {
        return;
    }
    const uint8_t* bitmap = font->GetFontRes(code);
    if (bitmap == nullptr) {
        return;
    }
    const int32_t width = static_cast<int32_t>(font->GetCharWidth(code));
    const int32_t height = static_cast<int32_t>(font->GetCharHeight(code));
    for (int32_t y = 0; y < height; ++y) {
        const int32_t targetY = point.y + y;
        if (targetY < 0 || targetY >= targetHeight) {
            continue;
        }
        for (int32_t x = 0; x < width; ++x) {
            const int32_t targetX = point.x + x;
            if (targetX < 0 || targetX >= targetWidth) {
                continue;
            }
            const uint32_t bit = static_cast<uint32_t>(y * width + x);
            if (((bitmap[bit >> 3] >> (bit & 7)) & 1) == 0) {
                continue;
            }
            if (!transformed) {
                target[static_cast<size_t>(targetY) * targetWidth + targetX] =
                    static_cast<uint32_t>(color) | 0x7fff0000;
                continue;
            }
            const int32_t left = std::max(0, uiTransform.MapX(targetX));
            const int32_t right = std::min(uiTransform.targetWidth, uiTransform.MapX(targetX + 1));
            const int32_t top = std::max(0, uiTransform.MapY(targetY));
            const int32_t bottom = std::min(uiTransform.targetHeight, uiTransform.MapY(targetY + 1));
            for (int32_t pixelY = top; pixelY < bottom; ++pixelY) {
                uint32_t* row = target + static_cast<size_t>(pixelY) * uiTransform.targetWidth;
                for (int32_t pixelX = left; pixelX < right; ++pixelX) {
                    row[pixelX] = static_cast<uint32_t>(color) | 0x7fff0000;
                }
            }
        }
    }
}

Font* StringManager::GetFont() const
{
    return font.get();
}

void SetFontRenderProperties(StringManager* manager, uint32_t* target,
                             int32_t width, int32_t height)
{
    manager->SetRenderProperties(target, width, height);
}

} // namespace soft3d
