#include "soft3d/Bsp.hpp"

#include "soft3d/Camera.hpp"
#include "soft3d/Renderer.hpp"
#include "soft3d/Texture.hpp"
#include "soft3d/s3dFilePak.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace soft3d {
namespace {

uint32_t Read32(const uint8_t* input)
{
    return static_cast<uint32_t>(input[0]) |
           (static_cast<uint32_t>(input[1]) << 8) |
           (static_cast<uint32_t>(input[2]) << 16) |
           (static_cast<uint32_t>(input[3]) << 24);
}

Fixed PlaneDistance(const BspPlane& plane, const Vec3& point)
{
    if (plane.type < 3) {
        return AddFixed((&point.x)[plane.type], plane.distance);
    }
    return AddFixed(Dot(plane.normal, point), plane.distance);
}

Vec3 RotateDirection(const Matrix4& matrix, const Vec3& value)
{
    return {
        Dot({matrix.values[0], matrix.values[4], matrix.values[8]}, value),
        Dot({matrix.values[1], matrix.values[5], matrix.values[9]}, value),
        Dot({matrix.values[2], matrix.values[6], matrix.values[10]}, value)
    };
}

Fixed AccumulateProducts2(Fixed firstLeft, Fixed firstRight, Fixed secondLeft, Fixed secondRight)
{
    const uint64_t product = static_cast<uint64_t>(static_cast<int64_t>(firstLeft) * firstRight) +
                             static_cast<uint64_t>(static_cast<int64_t>(secondLeft) * secondRight);
    return static_cast<Fixed>(static_cast<uint32_t>(product >> 16));
}

uint32_t ReciprocalTable(uint32_t index)
{
    if (index == 0) {
        return 0x7fffffff;
    }
    return static_cast<uint32_t>(0x40000000ULL / index);
}

uint32_t ReciprocalMagnitude(uint32_t value)
{
    if (value < 0x10000) {
        return ReciprocalTable(value) << 2;
    }
    if (value < 0x40000) {
        return ReciprocalTable(value >> 2);
    }
    if (value < 0x100000) {
        return ReciprocalTable(value >> 4) >> 2;
    }
    if (value < 0x400000) {
        return ReciprocalTable(value >> 6) >> 4;
    }
    if (value < 0x1000000) {
        return ReciprocalTable(value >> 8) >> 6;
    }
    if (value < 0x4000000) {
        return ReciprocalTable(value >> 10) >> 8;
    }
    return ReciprocalTable(value >> 12) >> 10;
}

Fixed ReciprocalSigned(Fixed value)
{
    return value < 1 ? -static_cast<Fixed>(ReciprocalMagnitude(
                           static_cast<uint32_t>(-static_cast<int64_t>(value))))
                     : static_cast<Fixed>(ReciprocalMagnitude(static_cast<uint32_t>(value)));
}

uint32_t PerspectiveReciprocal(Fixed depth)
{
    uint32_t value = static_cast<uint32_t>(depth) >> 5;
    uint32_t normalization = 16;
    if ((value & 0xffff0000U) != 0) {
        normalization = 0;
        if ((value & 0xff000000U) == 0) {
            normalization = 8;
            value <<= 8;
        }
        if ((value & 0xf0000000U) == 0) {
            normalization += 4;
            value <<= 4;
        }
        if ((value & 0xc0000000U) == 0) {
            normalization += 2;
            value <<= 2;
        }
        if ((value & 0x7fffffffU) == 0) {
            normalization += 1;
            value <<= 1;
        }
        value >>= 16;
    }
    return (ReciprocalTable(value) >> ((16 - normalization) & 0xff)) << 5;
}

struct ClipVertex {
    Vec3 world;
    Vec3 camera;
};

std::vector<ClipVertex> ClipPolygon(const std::vector<ClipVertex>& input, const BspPlane& plane,
                                    bool cameraSpace = true)
{
    std::vector<ClipVertex> output;
    if (input.empty()) {
        return output;
    }
    ClipVertex previous = input.back();
    Fixed previousDistance = PlaneDistance(plane, cameraSpace ? previous.camera : previous.world);
    for (const ClipVertex& current : input) {
        const Fixed currentDistance = PlaneDistance(plane, cameraSpace ? current.camera : current.world);
        const bool currentInside = currentDistance >= 0;
        const bool previousInside = previousDistance >= 0;
        if (currentInside != previousInside) {
            const Fixed denominator = SubtractFixed(previousDistance, currentDistance);
            if (denominator != 0) {
                const Fixed factor = static_cast<Fixed>(
                    (static_cast<int64_t>(previousDistance) * 0x10000) / denominator);
                ClipVertex intersection;
                for (std::size_t axis = 0; axis < 3; ++axis) {
                    const Fixed worldDelta = SubtractFixed((&current.world.x)[axis],
                                                           (&previous.world.x)[axis]);
                    const Fixed cameraDelta = SubtractFixed((&current.camera.x)[axis],
                                                            (&previous.camera.x)[axis]);
                    (&intersection.world.x)[axis] = AddFixed((&previous.world.x)[axis],
                        FixedMultiply(worldDelta, factor));
                    (&intersection.camera.x)[axis] = AddFixed((&previous.camera.x)[axis],
                        FixedMultiply(cameraDelta, factor));
                }
                output.push_back(intersection);
            }
        }
        if (currentInside) {
            output.push_back(current);
        }
        previous = current;
        previousDistance = currentDistance;
    }
    return output;
}

BspPlane NormalizePlane(std::array<Fixed, 4> values)
{
    Fixed magnitude = AddFixed(AddFixed(AbsFixed(values[0]), AbsFixed(values[1])),
                               AbsFixed(values[2]));
    Fixed threshold = 0xb50000;
    unsigned shift = 0;
    while (magnitude > threshold) {
        threshold = ShiftLeftFixed(threshold, 1);
        shift += 2;
    }
    const Vec3 scaled = {values[0] >> shift, values[1] >> shift, values[2] >> shift};
    Fixed squaredLength = SquaredLength(scaled);
    if (squaredLength < 0x4000) {
        squaredLength = FixedInverseSqrt(ShiftLeftFixed(squaredLength, 12)) >> shift;
        for (Fixed& value : values) {
            value = FixedMultiply(ShiftLeftFixed(value, 6), squaredLength);
        }
    } else {
        squaredLength = FixedInverseSqrt(squaredLength) >> shift;
        for (Fixed& value : values) {
            value = FixedMultiply(value, squaredLength);
        }
    }
    return {{values[0], values[1], values[2]}, values[3], 3, 0};
}

std::vector<BspPlane> BuildClipPlanes(const BspRenderState& state)
{
    Matrix4 projection = state.projection;
    if (state.screenCenterX != 0) {
        projection.values[0] = FixedDivide(state.screenScaleX, state.screenCenterX);
    }
    if (state.screenCenterY != 0) {
        projection.values[5] = FixedDivide(state.screenScaleY, state.screenCenterY);
    }
    const Matrix4& matrix = Multiply(state.worldToCamera, projection);
    std::vector<BspPlane> planes;
    planes.reserve(6);
    planes.push_back(NormalizePlane({
        AddFixed(matrix.values[3], matrix.values[0]),
        AddFixed(matrix.values[7], matrix.values[4]),
        AddFixed(matrix.values[11], matrix.values[8]),
        AddFixed(matrix.values[15], matrix.values[12])}));
    planes.push_back(NormalizePlane({
        SubtractFixed(matrix.values[3], matrix.values[0]),
        SubtractFixed(matrix.values[7], matrix.values[4]),
        SubtractFixed(matrix.values[11], matrix.values[8]),
        SubtractFixed(matrix.values[15], matrix.values[12])}));
    planes.push_back(NormalizePlane({
        SubtractFixed(matrix.values[3], matrix.values[1]),
        SubtractFixed(matrix.values[7], matrix.values[5]),
        SubtractFixed(matrix.values[11], matrix.values[9]),
        SubtractFixed(matrix.values[15], matrix.values[13])}));
    planes.push_back(NormalizePlane({
        AddFixed(matrix.values[3], matrix.values[1]),
        AddFixed(matrix.values[7], matrix.values[5]),
        AddFixed(matrix.values[11], matrix.values[9]),
        AddFixed(matrix.values[15], matrix.values[13])}));
    std::array<Fixed, 4> near = {
        SubtractFixed(matrix.values[3], matrix.values[2]),
        SubtractFixed(matrix.values[7], matrix.values[6]),
        SubtractFixed(matrix.values[11], matrix.values[10]),
        SubtractFixed(matrix.values[15], matrix.values[14])};
    for (Fixed& value : near) {
        value = FixedMultiply(value, 0x4000000);
    }
    planes.push_back(NormalizePlane(near));
    planes.push_back(NormalizePlane({
        AddFixed(matrix.values[3], matrix.values[2]),
        AddFixed(matrix.values[7], matrix.values[6]),
        AddFixed(matrix.values[11], matrix.values[10]),
        AddFixed(matrix.values[15], matrix.values[14])}));
    return planes;
}

} // namespace

result LoadS3dStyleResource(Bsp* bsp, const char16_t* fileName, s3dFilePak* filePak)
{
    if (bsp == nullptr || fileName == nullptr || filePak == nullptr) {
        return S3D_PARAM;
    }
    bsp->ResetLightStyles();
    result status = filePak->Select(fileName);
    if (status != S3D_OK) {
        return S3D_FILE;
    }
    filePak->Seek(0, SEEK_END);
    const int byteCount = filePak->Tell();
    if (byteCount == S3D_EOF || byteCount < 0) {
        return S3D_UNKNOWN;
    }
    try {
        std::vector<uint8_t> bytes(static_cast<std::size_t>(byteCount));
        filePak->Seek(0, SEEK_SET);
        status = filePak->Read(bytes.data(), byteCount);
        if (status != S3D_OK) {
            return status;
        }
        std::size_t position = 0;
        for (std::size_t index = 0; index < bsp->lightStyles.size(); ++index) {
            if (position >= bytes.size()) {
                bsp->ResetLightStyles();
                return S3D_FORMAT;
            }
            BspLightStyle& style = bsp->lightStyles[index];
            style.frameCount = bytes[position++];
            style.frames.reserve(style.frameCount);
            style.enabled = 1;
            bool terminated = false;
            while (position < bytes.size()) {
                const uint8_t value = bytes[position++];
                if (value == 0xff) {
                    terminated = true;
                    break;
                }
                if (value > 0x10 || style.frames.size() >= style.frameCount) {
                    bsp->ResetLightStyles();
                    return S3D_FORMAT;
                }
                style.frames.push_back(value);
            }
            if (!terminated) {
                bsp->ResetLightStyles();
                return S3D_FORMAT;
            }
        }
        return S3D_OK;
    } catch (const std::bad_alloc&) {
        bsp->ResetLightStyles();
        return S3D_MEMORY;
    }
}

void Bsp::AdvanceLightStyles()
{
    for (std::size_t index = 1; index < lightStyles.size() - 1; ++index) {
        BspLightStyle& style = lightStyles[index];
        if (style.enabled == 0 || style.frameCount == 0 || style.frames.empty()) {
            style.light = 0;
            continue;
        }
        const std::size_t position = std::min<std::size_t>(style.position,
                                                           style.frames.size() - 1);
        style.light = style.frames[position];
        style.position = static_cast<uint8_t>((position + 1) % style.frameCount);
    }
}

void Bsp::SetLightStyleEnabled(uint8_t index, uint8_t enabled)
{
    lightStyles[index].enabled = enabled;
    AdvanceLightStyles();
}

void Bsp::SetScriptVectors(const Vec3& first, const Vec3& second)
{
    scriptVectors = {first, second};
}

const Vec3& Bsp::GetScriptVector(int index) const
{
    if (index < 0 || index >= static_cast<int>(scriptVectors.size())) {
        throw std::out_of_range("BSP script vector index");
    }
    return scriptVectors[static_cast<std::size_t>(index)];
}

void Bsp::Update()
{
    AdvanceLightStyles();
}

int32_t Bsp::FindLeaf(const Vec3& position) const
{
    if (nodes.empty() || leaves.empty()) {
        return -1;
    }
    int32_t index = 0;
    while (index >= 0) {
        const BspNode& node = nodes[static_cast<std::size_t>(index)];
        const Fixed distance = PlaneDistance(planes[node.planeIndex], position);
        index = node.children[distance > 0 ? 0 : 1];
    }
    return -index;
}

std::vector<uint8_t> Bsp::DecompressPVS(int32_t cluster) const
{
    if (pvs.size() < 4 || cluster < 0) {
        return {};
    }
    const uint32_t clusterCount = Read32(pvs.data());
    const std::size_t byteCount = (clusterCount + 7) >> 3;
    if (static_cast<uint32_t>(cluster) >= clusterCount ||
        static_cast<std::size_t>(cluster + 1) * 4 > pvs.size()) {
        return {};
    }
    const uint32_t offset = Read32(pvs.data() + cluster * 4 + 4);
    if (offset > pvs.size()) {
        return {};
    }
    std::vector<uint8_t> output;
    output.reserve(byteCount);
    std::size_t position = offset;
    while (output.size() < byteCount && position < pvs.size()) {
        const uint8_t value = pvs[position++];
        if (value == 0) {
            if (position >= pvs.size()) {
                return {};
            }
            const uint8_t count = pvs[position++];
            if (count > byteCount - output.size()) {
                return {};
            }
            output.insert(output.end(), count, 0);
        } else {
            output.push_back(value);
        }
    }
    if (output.size() != byteCount) {
        return {};
    }
    return output;
}

void Bsp::MarkVisibleLeaves()
{
    if (currentCluster == previousCluster) {
        return;
    }
    previousCluster = currentCluster;
    ++leafMarkCounter;
    decompressedPVS = DecompressPVS(currentCluster);
    if (currentCluster < 0) {
        return;
    }
    for (BspLeaf& leaf : leaves) {
        if (leaf.cluster < 0) {
            continue;
        }
        const uint32_t cluster = leaf.cluster;
        if (cluster / 8 >= decompressedPVS.size() ||
            ((decompressedPVS[cluster / 8] >> (cluster & 7)) & 1) == 0) {
            continue;
        }
        if (leaf.renderMarker != static_cast<int32_t>(leafMarkCounter)) {
            leaf.renderMarker = static_cast<int32_t>(leafMarkCounter);
            int32_t parent = leaf.parentIndex;
            while (parent >= 0 &&
                   nodes[static_cast<std::size_t>(parent)].renderMarker !=
                       static_cast<int32_t>(leafMarkCounter)) {
                BspNode& node = nodes[static_cast<std::size_t>(parent)];
                node.renderMarker = static_cast<int32_t>(leafMarkCounter);
                parent = node.parentIndex;
            }
        }
    }
}

void Bsp::SubmitFace(uint32_t index, uint32_t planeMask, const BspPlane* facingPlane)
{
    if (index >= faces.size() || visibleFaceFlags[index] != 0) {
        return;
    }
    const BspFace& face = faces[index];
    if ((face.planeSide & 3) != 0) {
        return;
    }
    const BspPlane& plane = facingPlane != nullptr ? *facingPlane : planes[face.planeIndex];
    const Fixed distance = PlaneDistance(plane, renderState.cameraPosition);
    if ((distance > 0x28f && (face.planeSide & 0x800) != 0) ||
        (distance < -0x28f && (face.planeSide & 0x800) == 0)) {
        return;
    }
    visibleFaceFlags[index] = 1;
    visibleFaces.push_back(index);
    visibleFacePlaneMasks.push_back(planeMask);
}

void Bsp::TraverseVisibleNode(int32_t index, uint32_t planeMask)
{
    if (index < 0) {
        const int32_t leafIndex = -index;
        if (leafIndex < 0 || static_cast<std::size_t>(leafIndex) >= leaves.size()) {
            return;
        }
        BspLeaf& leaf = leaves[static_cast<std::size_t>(leafIndex)];
        if (leaf.renderMarker != static_cast<int32_t>(leafMarkCounter)) {
            return;
        }
        for (uint16_t offset = 0; offset < leaf.visibleFaceCount; ++offset) {
            faces[visFaces[leaf.firstVisibleFace + offset]].renderMarker =
                static_cast<int32_t>(frameCounter);
        }
        for (uint16_t offset = 0; offset < leaf.visibleEntityCount; ++offset) {
            const uint32_t entityIndex = visibleEntityIndices[leaf.firstVisibleEntity + offset];
            if (entityIndex < entities.size() && entities[entityIndex] != nullptr) {
                entities[entityIndex]->lastVisibleFrame = frameCounter;
            }
        }
        for (uint16_t offset = 0; offset < leaf.visibleBrushCount; ++offset) {
            const uint32_t brushIndex = leafVisibleBrushes[leaf.firstVisibleBrush + offset];
            visBrushes[brushIndex].renderMarker = frameCounter;
            visBrushes[brushIndex].planeMask = static_cast<int16_t>(planeMask);
        }
        return;
    }
    if (static_cast<std::size_t>(index) >= nodes.size()) {
        return;
    }
    const BspNode& node = nodes[static_cast<std::size_t>(index)];
    if (node.renderMarker != static_cast<int32_t>(leafMarkCounter)) {
        return;
    }
    for (std::size_t planeIndex = 0; planeIndex < 4; ++planeIndex) {
        if ((planeMask & (1U << planeIndex)) == 0) {
            continue;
        }
        const BspPlane& plane = renderState.clipPlanes[planeIndex];
        Vec3 positive;
        Vec3 negative;
        for (std::size_t axis = 0; axis < 3; ++axis) {
            if ((&plane.normal.x)[axis] < 0) {
                (&positive.x)[axis] = node.mins[axis];
                (&negative.x)[axis] = node.maxs[axis];
            } else {
                (&positive.x)[axis] = node.maxs[axis];
                (&negative.x)[axis] = node.mins[axis];
            }
        }
        positive = {ShiftLeftFixed(positive.x, 16), ShiftLeftFixed(positive.y, 16),
                    ShiftLeftFixed(positive.z, 16)};
        negative = {ShiftLeftFixed(negative.x, 16), ShiftLeftFixed(negative.y, 16),
                    ShiftLeftFixed(negative.z, 16)};
        if (PlaneDistance(plane, positive) <= 0) {
            return;
        }
        if (PlaneDistance(plane, negative) >= 0) {
            planeMask &= ~(1U << planeIndex);
        }
    }
    const Fixed distance = PlaneDistance(planes[node.planeIndex], renderState.cameraPosition);
    const int near = distance < 0 ? 1 : 0;
    TraverseVisibleNode(node.children[near], planeMask);
    for (uint16_t offset = 0; offset < node.faceCount; ++offset) {
        const uint32_t faceIndex = node.firstFace + offset;
        if (faces[faceIndex].renderMarker == static_cast<int32_t>(frameCounter)) {
            SubmitFace(faceIndex, planeMask, &planes[node.planeIndex]);
        }
    }
    TraverseVisibleNode(node.children[1 - near], planeMask);
}

void Bsp::PrepareRender(const BspRenderState& state)
{
    renderState = state;
    renderState.clipPlanes = BuildClipPlanes(state);
    visibleFaces.clear();
    visibleFacePlaneMasks.clear();
    visibleFaceFlags.assign(faces.size(), 0);
    if (nodes.empty()) {
        currentCluster = -1;
        return;
    }
    ++frameCounter;
    const int32_t leafIndex = FindLeaf(renderState.cameraPosition);
    currentCluster = leafIndex < 0 ? -1 : leaves[leafIndex].cluster;
    MarkVisibleLeaves();
    TraverseVisibleNode(0, 0x1f);
    for (const BspVisBrush& brush : visBrushes) {
        if (brush.renderMarker != frameCounter) {
            continue;
        }
        for (uint16_t offset = 0; offset < brush.faceCount; ++offset) {
            SubmitFace(brush.firstFace + offset, static_cast<uint16_t>(brush.planeMask));
        }
    }
    for (const uint32_t faceIndex : visibleFaces) {
        BuildLightmap(faces[faceIndex]);
    }
}

void Bsp::PostUpdateEntities()
{
    for (auto& entity : entities) {
        if (entity != nullptr) {
            entity->PostUpdate();
        }
    }
}

void Bsp::SubmitVisibleEntities(RenderQueues& queues)
{
    for (const uint32_t index : visibleEntityIndices) {
        if (index >= entities.size()) {
            continue;
        }
        BspEntity* entity = entities[index].get();
        if (entity == nullptr) {
            continue;
        }
        if (entity->lastVisibleFrame == frameCounter) {
            entity->Submit(queues);
            --entity->lastVisibleFrame;
        }
    }
}

Bsp::LightmapMapping Bsp::BuildLightmapMapping(const BspFace& face) const
{
    const BspTexInfo& info = texInfo[static_cast<std::size_t>(face.texInfoIndex)];
    const Vec3 uAxis = {info.textureMapping[0], info.textureMapping[1], info.textureMapping[2]};
    const Vec3 vAxis = {info.textureMapping[4], info.textureMapping[5], info.textureMapping[6]};
    const Vec3 rotatedU = RotateDirection(renderState.worldToCamera, uAxis);
    const Vec3 rotatedV = RotateDirection(renderState.worldToCamera, vAxis);
    LightmapMapping mapping;
    mapping.rayUX = FixedMultiply(rotatedU.x, renderState.inverseScreenScaleX);
    mapping.rayUY = FixedMultiply(-rotatedU.y, renderState.inverseScreenScaleY);
    mapping.rayUZ = rotatedU.z;
    mapping.rayVX = FixedMultiply(rotatedV.x, renderState.inverseScreenScaleX);
    mapping.rayVY = FixedMultiply(-rotatedV.y, renderState.inverseScreenScaleY);
    mapping.rayVZ = rotatedV.z;
    mapping.baseU = AddFixed(SubtractFixed(Dot(renderState.cameraPosition, uAxis),
                                           face.lightmapMin[0] * 0x10000), info.textureMapping[3]);
    mapping.baseV = AddFixed(SubtractFixed(Dot(renderState.cameraPosition, vAxis),
                                           face.lightmapMin[1] * 0x10000), info.textureMapping[7]);
    mapping.maxU = (face.lightmapSize[0] << 16) - 1;
    mapping.maxV = (face.lightmapSize[1] << 16) - 1;
    if (renderState.highPrecision) {
        mapping.preciseRayUX = (static_cast<int64_t>(rotatedU.x) *
                                renderState.preciseInverseScreenScaleX) >> 16;
        mapping.preciseRayUY = (-static_cast<int64_t>(rotatedU.y) *
                                renderState.preciseInverseScreenScaleY) >> 16;
        mapping.preciseRayVX = (static_cast<int64_t>(rotatedV.x) *
                                renderState.preciseInverseScreenScaleX) >> 16;
        mapping.preciseRayVY = (-static_cast<int64_t>(rotatedV.y) *
                                renderState.preciseInverseScreenScaleY) >> 16;
    }
    return mapping;
}

result Bsp::BuildLightmap(BspFace& face)
{
    face.lightmapPixels.clear();
    if (face.texInfoIndex < 0) {
        return S3D_OK;
    }
    const std::size_t sampleCount = static_cast<std::size_t>(face.lightmapSampleCount);
    const bool hasLightmapSamples = face.lightmapOffset >= 0;
    std::size_t blockCount = 1;
    if (hasLightmapSamples) {
        for (std::size_t index = 1; index < face.styles.size(); ++index) {
            if (face.styles[index] == 0) {
                break;
            }
            ++blockCount;
        }
    }
    const std::size_t lightmapOffset = static_cast<std::size_t>(face.lightmapOffset);
    if (sampleCount == 0 || (hasLightmapSamples &&
        (lightmapOffset > lightmapData.size() ||
         sampleCount * blockCount > lightmapData.size() - lightmapOffset))) {
        return S3D_FORMAT;
    }
    std::vector<int32_t> intensity(sampleCount, 0);
    if (hasLightmapSamples) {
        const uint8_t* samples = lightmapData.data() + lightmapOffset;
        for (std::size_t index = 0; index < sampleCount; ++index) {
            intensity[index] = samples[index] * 0x100;
        }
        std::size_t offset = sampleCount;
        for (std::size_t styleIndex = 1; styleIndex < face.styles.size(); ++styleIndex) {
            const uint8_t serializedStyle = face.styles[styleIndex];
            if (serializedStyle == 0) {
                break;
            }
            const int shift = lightStyles[serializedStyle].light;
            for (std::size_t index = 0; index < sampleCount; ++index) {
                const int32_t value = shift >= 32
                    ? 0 : static_cast<int32_t>(static_cast<uint32_t>(samples[offset + index]) << shift);
                intensity[index] = static_cast<int32_t>(static_cast<uint32_t>(intensity[index]) +
                                                        static_cast<uint32_t>(value));
            }
            offset += sampleCount;
        }
    }
    if (hasLightmapSamples || !lightmapData.empty()) {
        for (int32_t& value : intensity) {
            if (value < 0xff00) {
                value = (0xff00 - value) >> 3;
                if (value < 0x20) {
                    value = 0x20;
                }
            } else {
                value = 0x20;
            }
        }
    }
    const BspTexInfo& info = texInfo[static_cast<std::size_t>(face.texInfoIndex)];
    const Texture* texture = info.texture;
    if (texture == nullptr || texture->GetPixels() == nullptr || texture->GetPalette() == nullptr ||
        texture->GetWidth() == 0 || texture->GetHeight() == 0) {
        return S3D_FORMAT;
    }
    const std::size_t paletteBytes = (texture->GetType() & 0xc0) == 0x40
        ? static_cast<std::size_t>(texture->GetPaletteSize()) << 6
        : static_cast<std::size_t>(texture->GetPaletteSize()) << 1;
    const int width = face.lightmapPowerOfTwoWidth;
    const int height = face.lightmapSize[1];
    const int sampleWidth = (face.lightmapSize[0] >> 4) + 1;
    const int generatedWidth = (face.lightmapSize[0] >> 4) << 4;
    const int generatedHeight = (face.lightmapSize[1] >> 4) << 4;
    face.lightmapPixels.resize(static_cast<std::size_t>(width) * height);
    const int scrollU = FixedMultiply(static_cast<Fixed>(frameCounter << 16), face.textureMin[0]) >> 16;
    const int scrollV = FixedMultiply(static_cast<Fixed>(frameCounter << 16), face.textureMin[1]) >> 16;
    for (int y = 0; y < generatedHeight; ++y) {
        const int sampleY = y >> 4;
        const int fractionY = y & 15;
        for (int x = 0; x < generatedWidth; ++x) {
            const int sampleX = x >> 4;
            const int fractionX = x & 15;
            const std::size_t top = sampleY * sampleWidth + sampleX;
            const std::size_t bottom = top + sampleWidth;
            if (bottom + 1 >= intensity.size()) {
                std::fprintf(stderr, "lightmap sample overflow: count=%zu width=%d height=%d sw=%d x=%d y=%d top=%zu bottom=%zu\n",
                             intensity.size(), width, height, sampleWidth, x, y, top, bottom);
                return S3D_FORMAT;
            }
            const int32_t topLeft = intensity[top];
            const int32_t topRight = intensity[top + 1];
            const int32_t bottomLeft = intensity[bottom];
            const int32_t bottomRight = intensity[bottom + 1];
            const int32_t left = topLeft + ((bottomLeft - topLeft) >> 4) * fractionY;
            const int32_t right = topRight + ((bottomRight - topRight) >> 4) * fractionY;
            const int32_t value = left + ((right - left) >> 4) * fractionX;
            const int textureX = static_cast<int>((texture->GetWidth() - 1) &
                static_cast<uint32_t>(face.lightmapMin[0] + scrollU + x));
            const int textureY = static_cast<int>((texture->GetHeight() - 1) &
                static_cast<uint32_t>(face.lightmapMin[1] + scrollV + y));
            const uint8_t texel = texture->GetPixels()[textureY * texture->GetWidth() + textureX];
            std::size_t paletteOffset = static_cast<std::size_t>(texel) * 64 +
                ((static_cast<uint32_t>(value) & 0xff00) >> 7);
            paletteOffset = std::min(paletteOffset, paletteBytes - 2);
            uint16_t color;
            std::memcpy(&color, texture->GetPalette() + paletteOffset, sizeof(color));
            face.lightmapPixels[static_cast<std::size_t>(y) * width + x] = color;
        }
    }
    return S3D_OK;
}

std::vector<Bsp::ProjectedVertex> Bsp::ProjectFace(const BspFace& face, uint32_t planeMask)
{
    std::vector<ClipVertex> polygon;
    polygon.reserve(face.edgeCount);
    for (uint32_t index = 0; index < face.edgeCount; ++index) {
        const int32_t faceEdge = faceEdges[face.firstEdge + index];
        const std::size_t edgeIndex = static_cast<std::size_t>(
            faceEdge < 0 ? -static_cast<int64_t>(faceEdge) : faceEdge);
        const BspEdge& edge = edges[edgeIndex];
        const Vec3& world = vertices[faceEdge <= 0 ? edge.vertices[1] : edge.vertices[0]];
        polygon.push_back({world, Transform(renderState.worldToCamera, world)});
    }
    BspPlane nearPlane;
    nearPlane.normal = {0, 0, fixedOne};
    nearPlane.distance = -fixedOne;
    nearPlane.type = 2;
    polygon = ClipPolygon(polygon, nearPlane);
    for (std::size_t planeIndex = 0; planeIndex < 4; ++planeIndex) {
        if ((planeMask & (1U << planeIndex)) != 0) {
            polygon = ClipPolygon(polygon, renderState.clipPlanes[planeIndex], false);
            if (polygon.empty()) {
                break;
            }
        }
    }
    std::vector<ProjectedVertex> projected;
    projected.reserve(polygon.size());
    const Fixed maximumX = SubtractFixed(AddFixed(renderState.screenCenterX,
        renderState.screenCenterX), 0x8000);
    const Fixed maximumY = SubtractFixed(AddFixed(renderState.screenCenterY,
        renderState.screenCenterY), 0x8000);
    const Fixed projectionCenterX = SubtractFixed(renderState.screenCenterX, 0x8000);
    const Fixed projectionCenterY = SubtractFixed(renderState.screenCenterY, 0x8000);
    for (const ClipVertex& vertex : polygon) {
        const Fixed z = std::max(vertex.camera.z, fixedOne);
        const uint32_t reciprocal = PerspectiveReciprocal(z);
        Fixed x = AddFixed(FixedMultiply(
            FixedMultiply(vertex.camera.x, static_cast<Fixed>(reciprocal)) >> 8,
            renderState.screenScaleX), projectionCenterX);
        Fixed y = SubtractFixed(projectionCenterY, FixedMultiply(
            FixedMultiply(vertex.camera.y, static_cast<Fixed>(reciprocal)) >> 8,
            renderState.screenScaleY));
        x = std::clamp(x, static_cast<Fixed>(-0x8000), maximumX);
        y = std::clamp(y, static_cast<Fixed>(-0x8000), maximumY);
        projected.push_back({vertex.world, x, y, static_cast<Fixed>(reciprocal >> 8)});
    }
    return projected;
}

void Bsp::RasterizeFace(const BspFace& face, const LightmapMapping& mapping,
                        const std::vector<ProjectedVertex>& polygon)
{
    if (polygon.size() < 3 || (face.texInfoIndex >= 0 && face.lightmapPixels.empty()) ||
        renderer == nullptr || renderer->GetCurrentTexture() == nullptr) {
        return;
    }
    Texture* frameTexture = renderer->GetCurrentTexture();
    const int width = static_cast<int>(frameTexture->GetWidth());
    const int height = static_cast<int>(frameTexture->GetHeight());
    uint32_t* output = reinterpret_cast<uint32_t*>(frameTexture->GetPixels());
    const BspPlane& plane = planes[face.planeIndex];
    const Vec3 rotatedNormal = RotateDirection(renderState.worldToCamera, plane.normal);
    const Fixed reciprocal = static_cast<Fixed>(
        static_cast<uint32_t>(ReciprocalSigned(-PlaneDistance(plane, renderState.cameraPosition))) << 8);
    Fixed depthX = FixedMultiply(FixedMultiply(rotatedNormal.x, reciprocal),
                                 renderState.inverseScreenScaleX);
    if (depthX == 0) {
        depthX = 1;
    }
    const Fixed depthY = -FixedMultiply(FixedMultiply(rotatedNormal.y, reciprocal),
                                        renderState.inverseScreenScaleY);
    const Fixed depthBase = FixedMultiply(rotatedNormal.z, reciprocal);
    // PC high-resolution path: screen-space gradients with Camera::InverseScaleExtraBits more
    // fractional bits; per-pixel sums use 64-bit math.
    const bool precise = renderState.highPrecision;
    constexpr int preciseShift = 16 + Camera::InverseScaleExtraBits;
    const int64_t preciseDepthX = precise
        ? (static_cast<int64_t>(FixedMultiply(rotatedNormal.x, reciprocal)) *
           renderState.preciseInverseScreenScaleX) >> 16 : 0;
    const int64_t preciseDepthY = precise
        ? (-static_cast<int64_t>(FixedMultiply(rotatedNormal.y, reciprocal)) *
           renderState.preciseInverseScreenScaleY) >> 16 : 0;
    struct WalkEdge {
        int firstY;
        int lastY;
        Fixed x;
        Fixed step;
    };
    std::vector<WalkEdge> edges;
    edges.reserve(polygon.size());
    for (std::size_t index = 0; index < polygon.size(); ++index) {
        const ProjectedVertex& first = polygon[index];
        const ProjectedVertex& second = polygon[(index + 1) % polygon.size()];
        const int firstCeil = FixedToIntCeil(first.y);
        const int secondCeil = FixedToIntCeil(second.y);
        if (firstCeil == secondCeil) {
            continue;
        }
        const ProjectedVertex& top = first.y < second.y ? first : second;
        const ProjectedVertex& bottom = first.y < second.y ? second : first;
        Fixed step = 0;
        if (precise) {
            // The table reciprocal below only covers edges up to 512 pixels tall (the original
            // screen was 240); use an exact division for high-resolution frames.
            const int64_t edgeHeight = static_cast<int64_t>(bottom.y) - top.y;
            step = edgeHeight == 0 ? 0 : static_cast<Fixed>(
                ((static_cast<int64_t>(bottom.x) - top.x) << 16) / edgeHeight);
        } else {
            const Fixed reciprocal = FixedReciprocalUnsigned17(SubtractFixed(bottom.y, top.y));
            step = FixedMultiply(SubtractFixed(bottom.x, top.x), reciprocal);
        }
        const int firstY = std::min(firstCeil, secondCeil);
        const int lastY = std::max(firstCeil, secondCeil) - 1;
        const Fixed y = ShiftLeftFixed(firstY, 16);
        const Fixed x = AddFixed(AddFixed(top.x,
            FixedMultiply(SubtractFixed(y, top.y), step)), 0xffff);
        edges.push_back({firstY, lastY, x, step});
    }
    std::vector<WalkEdge*> active;
    active.reserve(edges.size());
    for (int y = 0; y < height; ++y) {
        active.clear();
        Fixed left = std::numeric_limits<Fixed>::max();
        Fixed right = std::numeric_limits<Fixed>::min();
        for (WalkEdge& edge : edges) {
            if (edge.firstY > y || edge.lastY < y) {
                continue;
            }
            active.push_back(&edge);
            left = std::min(left, edge.x);
            right = std::max(right, edge.x);
        }
        if (active.size() >= 2) {
            const int firstX = std::max(0, static_cast<int>(left >> 16));
            const int lastX = std::min(width, static_cast<int>(right >> 16));
            const Fixed sampleY = static_cast<Fixed>(y << 16);
            for (int x = firstX; x < lastX; ++x) {
                const Fixed sampleX = static_cast<Fixed>(x << 16);
                const Fixed dx = sampleX - renderState.screenCenterX;
                const Fixed dy = sampleY - renderState.screenCenterY;
                const Fixed depth = precise
                    ? static_cast<Fixed>(depthBase + ((static_cast<int64_t>(dx) * preciseDepthX +
                                                       static_cast<int64_t>(dy) * preciseDepthY) >>
                                                      preciseShift))
                    : AddFixed(AccumulateProducts2(dx, depthX, dy, depthY), depthBase);
                if (depth <= 0) {
                    continue;
                }
                const uint16_t depth16 = face.texInfoIndex < 0 ? 1 : static_cast<uint16_t>(depth >> 8);
                uint32_t& pixel = output[static_cast<std::size_t>(y) * width + x];
                const uint16_t oldDepth = static_cast<uint16_t>(pixel >> 16);
                if (oldDepth != 0 && depth16 <= oldDepth) {
                    continue;
                }
                if (face.texInfoIndex < 0) {
                    pixel = 0x00010000;
                    continue;
                }
                const Fixed rayU = precise
                    ? static_cast<Fixed>(mapping.rayUZ + ((static_cast<int64_t>(dx) * mapping.preciseRayUX +
                          static_cast<int64_t>(dy) * mapping.preciseRayUY) >> preciseShift))
                    : AddFixed(AccumulateProducts2(dx, mapping.rayUX, dy, mapping.rayUY), mapping.rayUZ);
                const Fixed rayV = precise
                    ? static_cast<Fixed>(mapping.rayVZ + ((static_cast<int64_t>(dx) * mapping.preciseRayVX +
                          static_cast<int64_t>(dy) * mapping.preciseRayVY) >> preciseShift))
                    : AddFixed(AccumulateProducts2(dx, mapping.rayVX, dy, mapping.rayVY), mapping.rayVZ);
                const uint32_t perspective = ReciprocalTable(
                    (static_cast<uint32_t>(depth) >> 7) & 0xffff) << 3;
                Fixed u = AddFixed(FixedMultiply(static_cast<Fixed>(perspective), rayU), mapping.baseU);
                Fixed v = AddFixed(FixedMultiply(static_cast<Fixed>(perspective), rayV), mapping.baseV);
                u = std::clamp(u, 0, mapping.maxU);
                v = std::clamp(v, 0, mapping.maxV);
                const uint32_t mask = ~0U << face.lightmapWidthShift;
                const int32_t lightmapIndex = static_cast<int32_t>(
                    (mask & static_cast<uint32_t>(v >> (16 - face.lightmapWidthShift))) +
                    static_cast<uint32_t>(u >> 16));
                if (lightmapIndex < 0 ||
                    static_cast<std::size_t>(lightmapIndex) >= face.lightmapPixels.size()) {
                    continue;
                }
                pixel = static_cast<uint32_t>(face.lightmapPixels[lightmapIndex]) |
                        (static_cast<uint32_t>(depth16) << 16);
            }
        }
        for (WalkEdge* edge : active) {
            edge->x = AddFixed(edge->x, edge->step);
        }
    }
}

void Bsp::Render()
{
    if (renderer != nullptr && renderer->GetCurrentTexture() != nullptr &&
        renderer->GetCurrentTexture()->GetPixels() != nullptr) {
        Texture* texture = renderer->GetCurrentTexture();
        uint32_t* pixels = reinterpret_cast<uint32_t*>(texture->GetPixels());
        const std::size_t count = static_cast<std::size_t>(texture->GetWidth()) * texture->GetHeight();
        for (std::size_t index = 0; index < count; ++index) {
            pixels[index] &= 0xffff;
        }
    }
    for (std::size_t position = 0; position < visibleFaces.size(); ++position) {
        const BspFace& face = faces[visibleFaces[position]];
        const LightmapMapping mapping = face.texInfoIndex < 0 ? LightmapMapping{}
                                                              : BuildLightmapMapping(face);
        const std::vector<ProjectedVertex> polygon =
            ProjectFace(face, visibleFacePlaneMasks[position]);
        RasterizeFace(face, mapping, polygon);
    }
}

bool Bsp::IsLeafVisible(int32_t leafIndex) const
{
    return leafIndex >= 0 && static_cast<std::size_t>(leafIndex) < leaves.size() &&
           leaves[static_cast<std::size_t>(leafIndex)].renderMarker ==
               static_cast<int32_t>(leafMarkCounter);
}

int32_t Bsp::GetCurrentCluster() const { return currentCluster; }
uint32_t Bsp::GetFrameCounter() const { return frameCounter; }
const std::vector<uint8_t>& Bsp::GetDecompressedPVS() const { return decompressedPVS; }
const std::vector<uint32_t>& Bsp::GetVisibleFaces() const { return visibleFaces; }

} // namespace soft3d
