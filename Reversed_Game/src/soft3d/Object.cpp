#include "soft3d/Object.hpp"

#include "soft3d/s3dResManager.hpp"

#include <algorithm>

namespace soft3d {
namespace {

ObjectBounds ToBounds(const std::array<int32_t, 6>& values)
{
    return {{values[0], values[1], values[2]}, {values[3], values[4], values[5]}};
}

} // namespace

Object::Object(Renderer* objectRenderer)
    : renderer(objectRenderer)
{
}

result Object::Load(s3dResManager* manager, const char16_t* entryName, int cacheLevel,
                    const char16_t* directory)
{
    resourceManager = manager;
    auto* resource = dynamic_cast<const ObjectRes*>(manager->GetResource(
        ResourceObject, cacheLevel, entryName, directory));
    if (resource == nullptr) {
        model = nullptr;
        return S3D_FILE;
    }
    SetModel(resource);
    return S3D_OK;
}

void Object::SetModel(const ObjectRes* resource)
{
    const ObjectRes* previousModel = model;
    const std::size_t previousCount = materialStates.size();
    const std::size_t count = resource != nullptr ? resource->GetObjects().size() : 0;
    const bool reuseMaterials = count == previousCount;
    model = resource;
    animation = nullptr;
    boneTrack = -1;
    matrixPalette.clear();
    if (!reuseMaterials) {
        textures.assign(count, nullptr);
        textureResources.assign(count, nullptr);
        detailTextures.assign(count, nullptr);
        detailTextureResources.assign(count, nullptr);
        materialStates.assign(count, MaterialState{});
    }
    for (std::size_t index = 0; index < count; ++index) {
        materialStates[index].blendMode = resource->GetObjects()[index].blendMode;
        if (!reuseMaterials || previousModel != resource) {
            materialStates[index].textureScrollU = resource->GetObjects()[index].textureScrollU;
            materialStates[index].textureScrollV = resource->GetObjects()[index].textureScrollV;
        }
    }
    if (model != nullptr) {
        primaryBounds = ToBounds(model->GetTrailer());
        worldBounds = primaryBounds;
        RebuildLocalCorners();
    }
}

result Object::LoadMaterials(s3dResManager* manager, int cacheLevel,
                             const char16_t* directory)
{
    resourceManager = manager;
    return LoadMaterials(cacheLevel, directory);
}

result Object::LoadMaterials(int cacheLevel, const char16_t* directory)
{
    if (model == nullptr || resourceManager == nullptr) {
        return S3D_FILE;
    }
    for (std::size_t index = 0; index < model->GetObjects().size(); ++index) {
        const SojObject& material = model->GetObjects()[index];
        if (material.hasTexture == 0) {
            continue;
        }
        std::u16string name = DecodeSojTextureName(material.packedTextureName);
        auto* resource = dynamic_cast<TextureRes*>(resourceManager->GetResource(
            ResourceTexture, cacheLevel, name.c_str(), directory));
        if (resource == nullptr) {
            return S3D_FILE;
        }
        textureResources[index] = resource;
        textures[index] = resource->GetTexture();
        if (material.hasDetailTexture != 0) {
            name += u"_alp";
            resource = dynamic_cast<TextureRes*>(resourceManager->GetResource(
                ResourceTexture, cacheLevel, name.c_str(), directory));
            if (resource == nullptr) {
                return S3D_FILE;
            }
            detailTextureResources[index] = resource;
            detailTextures[index] = resource->GetTexture();
        }
    }
    return S3D_OK;
}

void Object::SetTransformVectors(const std::array<Vec3, 4>& transform)
{
    position = transform[0];
    axisZ = transform[1];
    axisX = transform[2];
    axisY = transform[3];
    UpdateTransform();
}

void Object::ResetTransform()
{
    position = {};
    axisX = {fixedOne, 0, 0};
    axisY = {0, fixedOne, 0};
    axisZ = {0, 0, fixedOne};
    axisLengthX = fixedOne;
    axisLengthY = fixedOne;
    axisLengthZ = fixedOne;
}

void Object::RestoreAxes(const Vec3& newAxisZ, const Vec3& newAxisX, const Vec3& newAxisY)
{
    axisZ = newAxisZ;
    axisX = newAxisX;
    axisY = newAxisY;
}

void Object::SetModelMatrix(const Matrix4& matrix)
{
    modelMatrix = matrix;
}

void Object::SetSecondaryTransform(const Matrix4& matrix)
{
    secondaryTransform = matrix;
}

void Object::SetTransformMode(int mode)
{
    transformMode = mode;
    if (mode == 0) {
        renderCallbackMode = ObjectRenderMode::Normal;
    } else if (mode == 1) {
        renderCallbackMode = ObjectRenderMode::SecondaryStreams;
    } else if (mode == 2) {
        renderCallbackMode = ObjectRenderMode::Wireframe;
    }
}

void Object::RestorePosition(const Vec3& newPosition)
{
    position = newPosition;
}

void Object::SetPosition(const Vec3& newPosition)
{
    RestorePosition(newPosition);
    UpdateTransform();
}

void Object::SetAxisX(const Vec3& axis)
{
    axisX = axis;
    axisLengthX = Length(axis);
}

void Object::SetAxisY(const Vec3& axis)
{
    axisY = axis;
    axisLengthY = Length(axis);
}

void Object::SetAxisZ(const Vec3& axis)
{
    axisZ = axis;
    axisLengthZ = Length(axis);
}

void Object::RotateX(uint16_t angle)
{
    axisX = soft3d::Scale(Normalize(soft3d::RotateX(axisX, angle)), axisLengthX);
    axisY = soft3d::Scale(Normalize(soft3d::RotateX(axisY, angle)), axisLengthY);
    axisZ = soft3d::Scale(Normalize(soft3d::RotateX(axisZ, angle)), axisLengthZ);
}

void Object::RotateY(uint16_t angle)
{
    axisX = soft3d::Scale(Normalize(soft3d::RotateY(axisX, angle)), axisLengthX);
    axisY = soft3d::Scale(Normalize(soft3d::RotateY(axisY, angle)), axisLengthY);
    axisZ = soft3d::Scale(Normalize(soft3d::RotateY(axisZ, angle)), axisLengthZ);
}

void Object::RotateZ(uint16_t angle)
{
    axisX = soft3d::Scale(Normalize(soft3d::RotateZ(axisX, angle)), axisLengthX);
    axisY = soft3d::Scale(Normalize(soft3d::RotateZ(axisY, angle)), axisLengthY);
    axisZ = soft3d::Scale(Normalize(soft3d::RotateZ(axisZ, angle)), axisLengthZ);
}

void Object::Rotate(uint16_t xAngle, uint16_t yAngle, uint16_t zAngle)
{
    axisX = soft3d::Scale(Normalize(soft3d::Rotate(axisX, xAngle, yAngle, zAngle)), axisLengthX);
    axisY = soft3d::Scale(Normalize(soft3d::Rotate(axisY, xAngle, yAngle, zAngle)), axisLengthY);
    axisZ = soft3d::Scale(Normalize(soft3d::Rotate(axisZ, xAngle, yAngle, zAngle)), axisLengthZ);
}

void Object::Scale(Fixed x, Fixed y, Fixed z)
{
    axisX = soft3d::Scale(axisX, x);
    axisY = soft3d::Scale(axisY, y);
    axisZ = soft3d::Scale(axisZ, z);
    axisLengthX = FixedMultiply(axisLengthX, x);
    axisLengthY = FixedMultiply(axisLengthY, y);
    axisLengthZ = FixedMultiply(axisLengthZ, z);
}

void Object::UpdateTransform()
{
    if (model == nullptr) {
        return;
    }
    if (externalTransformEnabled) {
        modelMatrix = secondaryTransform;
        for (unsigned column = 0; column < 4; ++column) {
            modelMatrix.values[column * 4] = FixedMultiply(modelMatrix.values[column * 4],
                                                           axisLengthX);
            modelMatrix.values[column * 4 + 1] = FixedMultiply(modelMatrix.values[column * 4 + 1],
                                                               axisLengthY);
        }
    } else {
        modelMatrix = Matrix4::Identity();
        for (unsigned axis = 0; axis < 3; ++axis) {
            modelMatrix.values[axis] = (&axisX.x)[axis];
            modelMatrix.values[4 + axis] = (&axisY.x)[axis];
            modelMatrix.values[8 + axis] = (&axisZ.x)[axis];
        }
    }
    modelMatrix.values[12] = AddFixed(modelMatrix.values[12], position.x);
    modelMatrix.values[13] = AddFixed(modelMatrix.values[13], position.y);
    modelMatrix.values[14] = AddFixed(modelMatrix.values[14], position.z);
    if (externalTransformEnabled) {
        return;
    }
    UpdateWorldBounds();
}

void Object::UpdateWorldBounds()
{
    worldBounds.minimum = worldBounds.maximum = Transform(modelMatrix, localCorners[0]);
    for (std::size_t index = 1; index < localCorners.size(); ++index) {
        const Vec3 point = Transform(modelMatrix, localCorners[index]);
        worldBounds.minimum.x = std::min(worldBounds.minimum.x, point.x);
        worldBounds.minimum.y = std::min(worldBounds.minimum.y, point.y);
        worldBounds.minimum.z = std::min(worldBounds.minimum.z, point.z);
        worldBounds.maximum.x = std::max(worldBounds.maximum.x, point.x);
        worldBounds.maximum.y = std::max(worldBounds.maximum.y, point.y);
        worldBounds.maximum.z = std::max(worldBounds.maximum.z, point.z);
    }
}

void Object::UpdateFrustumVisibility()
{
    frustumCulled = false;
    if (renderer == nullptr || renderMode != ObjectRenderMode::Normal) {
        return;
    }
    const Matrix4& matrix = renderer->GetViewProjectionMatrix();
    std::array<std::array<Fixed, 4>, 5> planes{{
        {AddFixed(matrix.values[3], matrix.values[0]),
         AddFixed(matrix.values[7], matrix.values[4]),
         AddFixed(matrix.values[11], matrix.values[8]),
         AddFixed(matrix.values[15], matrix.values[12])},
        {SubtractFixed(matrix.values[3], matrix.values[0]),
         SubtractFixed(matrix.values[7], matrix.values[4]),
         SubtractFixed(matrix.values[11], matrix.values[8]),
         SubtractFixed(matrix.values[15], matrix.values[12])},
        {SubtractFixed(matrix.values[3], matrix.values[1]),
         SubtractFixed(matrix.values[7], matrix.values[5]),
         SubtractFixed(matrix.values[11], matrix.values[9]),
         SubtractFixed(matrix.values[15], matrix.values[13])},
        {AddFixed(matrix.values[3], matrix.values[1]),
         AddFixed(matrix.values[7], matrix.values[5]),
         AddFixed(matrix.values[11], matrix.values[9]),
         AddFixed(matrix.values[15], matrix.values[13])},
        {SubtractFixed(matrix.values[3], matrix.values[2]),
         SubtractFixed(matrix.values[7], matrix.values[6]),
         SubtractFixed(matrix.values[11], matrix.values[10]),
         SubtractFixed(matrix.values[15], matrix.values[14])},
    }};
    for (Fixed& value : planes[4]) {
        value = FixedMultiply(value, 0x4000000);
    }
    const std::array<std::size_t, 5> order{4, 0, 1, 2, 3};
    for (const std::size_t planeIndex : order) {
        auto& plane = planes[planeIndex];
        Fixed magnitude = AddFixed(AddFixed(AbsFixed(plane[0]), AbsFixed(plane[1])),
                                   AbsFixed(plane[2]));
        Fixed threshold = 0xb50000;
        unsigned shift = 0;
        while (magnitude > threshold) {
            threshold = ShiftLeftFixed(threshold, 1);
            shift += 2;
        }
        const Vec3 scaled{plane[0] >> shift, plane[1] >> shift, plane[2] >> shift};
        Fixed inverseLength = SquaredLength(scaled);
        if (inverseLength < 0x4000) {
            inverseLength = FixedInverseSqrt(ShiftLeftFixed(inverseLength, 12)) >> shift;
            for (Fixed& value : plane) {
                value = FixedMultiply(ShiftLeftFixed(value, 6), inverseLength);
            }
        } else {
            inverseLength = FixedInverseSqrt(inverseLength) >> shift;
            for (Fixed& value : plane) {
                value = FixedMultiply(value, inverseLength);
            }
        }
        const Vec3 point{
            plane[0] < 0 ? worldBounds.minimum.x : worldBounds.maximum.x,
            plane[1] < 0 ? worldBounds.minimum.y : worldBounds.maximum.y,
            plane[2] < 0 ? worldBounds.minimum.z : worldBounds.maximum.z,
        };
        if (AddFixed(Dot({plane[0], plane[1], plane[2]}, point), plane[3]) <= 0) {
            frustumCulled = true;
            return;
        }
    }
}

const Matrix4& Object::GetModelMatrix() const
{
    return modelMatrix;
}

void Object::SetAnimation(const Animation* resource)
{
    if (model == nullptr) {
        return;
    }
    if (resource == nullptr) {
        animation = nullptr;
        primaryBounds = ToBounds(model->GetTrailer());
        animationTime = 0;
        matrixPalette.clear();
        return;
    }
    if (animation == nullptr || animation->GetTrackCount() < resource->GetTrackCount()) {
        matrixPalette.resize(static_cast<uint16_t>(resource->GetTrackCount()));
    }
    if (resource->GetBoundingVolumeCount() != 0) {
        primaryBounds = ToBounds(resource->GetFirstBounds());
        secondaryBounds = ToBounds(resource->GetSecondBounds());
    }
    animationTime = resource->GetStartTime();
    animation = resource;
    animationSpeed = 300;
}

bool Object::AdvanceAnimation()
{
    if (model == nullptr || animation == nullptr || animationPaused) {
        return false;
    }
    const int32_t delta = static_cast<int32_t>(static_cast<uint32_t>(animationSpeed) *
                                               static_cast<uint32_t>(animationDirection));
    animationTime = AddFixed(animationTime, delta);
    bool completed = false;
    if (animationDirection == 1 && animationTime >= animation->GetEndTime()) {
        completed = true;
    }
    if (animationDirection == -1 && animationTime <= animation->GetStartTime()) {
        completed = true;
    }
    if (animationTime >= animation->GetEndTime()) {
        animationTime = loopAnimation == 1
            ? AddFixed(animation->GetStartTime(), SubtractFixed(animationTime, animation->GetEndTime()))
            : animation->GetEndTime();
    }
    if (animationTime < animation->GetStartTime()) {
        animationTime = loopAnimation == 1
            ? SubtractFixed(animation->GetEndTime(),
                            SubtractFixed(animation->GetStartTime(), animationTime))
            : animation->GetStartTime();
    }
    return completed;
}

void Object::SetAnimationTime(int32_t time)
{
    if (model == nullptr || animation == nullptr) {
        return;
    }
    animationTime = time;
    if (animationTime == -1) {
        animationTime = animation->GetEndTime();
    }
    if (animationTime > animation->GetEndTime()) {
        animationTime = animation->GetStartTime();
    }
}

void Object::SetAnimationPlayback(int32_t direction, int32_t loop)
{
    if (animation == nullptr) {
        return;
    }
    animationDirection = direction;
    loopAnimation = loop;
    animationTime = direction == 1 ? animation->GetStartTime() : animation->GetEndTime();
}

void Object::SetAnimationSpeed(int32_t speed)
{
    animationSpeed = speed;
}

void Object::SetAnimationPaused(bool paused)
{
    animationPaused = paused ? 1 : 0;
}

void Object::SetBoneTransform(int32_t track, const Matrix4& transform)
{
    boneTrack = track;
    boneTransform = transform;
}

Vec3 Object::SampleMorph(uint32_t target) const
{
    return animation != nullptr ? Transform(modelMatrix, animation->SampleMorph(target, animationTime))
                                : Vec3{};
}

result Object::LoadTextureOverride(uint32_t material, const char16_t* name, int level)
{
    if (resourceManager == nullptr || material >= textures.size()) {
        return S3D_PARAM;
    }
    auto* resource = dynamic_cast<TextureRes*>(resourceManager->GetResource(
        ResourceTexture, level, name));
    if (resource == nullptr) {
        return S3D_FILE;
    }
    textureResources[material] = resource;
    textures[material] = resource->GetTexture();
    return S3D_OK;
}

void Object::SetLightingEnabled(bool enabled) { lightingEnabled = enabled; }
void Object::SetAmbientLightOnly(bool enabled) { ambientLightOnly = enabled; }
void Object::SetExternalTransformEnabled(bool enabled) { externalTransformEnabled = enabled; }
void Object::SetObjectIntensity(Fixed intensity) { objectIntensity = intensity; }
void Object::SetDepthBias(Fixed bias) { depthBias = bias; }
void Object::SetSecondaryVertices(const SojVertices* vertices) { secondaryVertices = vertices; }
void Object::SetRenderMode(ObjectRenderMode mode)
{
    renderMode = static_cast<ObjectRenderMode>(static_cast<uint8_t>(mode));
}

void Object::SetMaterialIntensityBounce(uint32_t material, Fixed minimum, Fixed maximum,
                                        int32_t period)
{
    if (material >= materialStates.size()) {
        return;
    }
    MaterialState& state = materialStates[material];
    state.minimumIntensity = minimum;
    state.maximumIntensity = maximum;
    state.intensity = 0x1999;
    state.intensitySpeed = period == 0 ? 0 : FixedMultiply(
        SubtractFixed(maximum, minimum), FixedDivide(fixedOne, ShiftLeftFixed(period, 16)));
}

void Object::SetMaterialIntensityState(uint32_t material, Fixed minimum, Fixed maximum,
                                       Fixed intensity, Fixed speed)
{
    if (material < materialStates.size()) {
        MaterialState& state = materialStates[material];
        state.minimumIntensity = minimum;
        state.maximumIntensity = maximum;
        state.intensity = intensity;
        state.intensitySpeed = speed;
    }
}

void Object::RestoreAnimationState(int32_t paused, int32_t time, int32_t direction,
                                   int32_t loop, int32_t speed)
{
    animationPaused = paused;
    animationTime = time;
    animationDirection = direction;
    loopAnimation = loop;
    animationSpeed = speed;
}

void Object::SetMaterialBlendMode(uint32_t material, uint32_t mode)
{
    if (material < materialStates.size()) {
        materialStates[material].blendMode = mode;
    }
}

void Object::SetMaterialTextureScroll(uint32_t material, Fixed u, Fixed v)
{
    if (material < materialStates.size()) {
        materialStates[material].textureScrollU = u;
        materialStates[material].textureScrollV = v;
    }
}

void Object::SetMaterialTextureOffset(uint32_t material, Fixed u, Fixed v)
{
    if (material < materialStates.size()) {
        materialStates[material].textureU = u;
        materialStates[material].textureV = v;
    }
}

void Object::RebuildLocalCorners()
{
    const Vec3 center = ShiftRight(Add(primaryBounds.minimum, primaryBounds.maximum), 1);
    const Vec3 extent = ShiftRight(Subtract(primaryBounds.maximum, primaryBounds.minimum), 1);
    localCorners = {{
        {center.x - extent.x, center.y - extent.y, center.z - extent.z},
        {center.x - extent.x, center.y - extent.y, center.z + extent.z},
        {center.x + extent.x, center.y - extent.y, center.z + extent.z},
        {center.x + extent.x, center.y - extent.y, center.z - extent.z},
        {center.x - extent.x, center.y + extent.y, center.z - extent.z},
        {center.x - extent.x, center.y + extent.y, center.z + extent.z},
        {center.x + extent.x, center.y + extent.y, center.z + extent.z},
        {center.x + extent.x, center.y + extent.y, center.z - extent.z},
    }};
}

void Object::UpdateMatrixPalette()
{
    if (model == nullptr || animation == nullptr) {
        return;
    }
    Matrix4 transform = transformMode == 2
        ? Multiply(Multiply(modelMatrix, secondaryTransform), renderer->GetViewProjectionMatrix())
        : Multiply(modelMatrix, renderer->GetViewProjectionMatrix());
    const int32_t trackCount = animation->GetTrackCount();
    for (int32_t track = 0; track < trackCount; ++track) {
        Matrix4 sampled = animation->SampleTransform(static_cast<uint32_t>(track), animationTime);
        if (track == boneTrack) {
            sampled = Multiply(boneTransform, sampled);
        }
        matrixPalette[static_cast<std::size_t>(track)] = Multiply(sampled, transform);
    }
}

void Object::UpdateMaterial(MaterialState& state, const SojObject&,
                            const Texture* texture)
{
    state.intensity = AddFixed(state.intensity, state.intensitySpeed);
    if (state.intensity >= state.maximumIntensity) {
        state.intensity = state.maximumIntensity;
        state.intensitySpeed = NegateFixed(state.intensitySpeed);
    } else if (state.intensity <= state.minimumIntensity) {
        state.intensity = state.minimumIntensity;
        state.intensitySpeed = NegateFixed(state.intensitySpeed);
    }
    if (texture == nullptr) {
        return;
    }
    state.textureU = AddFixed(state.textureU, state.textureScrollU);
    const Fixed width = texture->GetFixedWidth();
    if (state.textureU >= width) {
        state.textureU = SubtractFixed(state.textureU, width);
    } else if (state.textureU <= NegateFixed(width)) {
        state.textureU = AddFixed(state.textureU, width);
    }
    state.textureV = AddFixed(state.textureV, state.textureScrollV);
    const Fixed height = texture->GetFixedHeight();
    if (state.textureV >= height) {
        state.textureV = SubtractFixed(state.textureV, height);
    } else if (state.textureV <= NegateFixed(height)) {
        state.textureV = AddFixed(state.textureV, height);
    }
}

void Object::Render()
{
    switch (renderCallbackMode) {
    case ObjectRenderMode::Normal:
        RenderNormal();
        break;
    case ObjectRenderMode::SecondaryStreams:
        RenderSecondaryStreams();
        break;
    case ObjectRenderMode::Wireframe:
        RenderWireframe();
        break;
    }
}

void Object::RenderNormal()
{
    if (model == nullptr) {
        return;
    }
    const Fixed previousMinimum = renderer->GetMinimumIntensity();
    const Fixed previousObject = renderer->GetObjectIntensity();
    renderer->SetModelMatrix(modelMatrix);
    if (animation != nullptr) {
        UpdateMatrixPalette();
    }
    renderer->SetObjectIntensity(objectIntensity);
    renderer->SetLightingEnabled(lightingEnabled);
    renderer->SetDepthTestEnabled(true);
    renderer->SetAmbientLightOnly(ambientLightOnly);
    renderer->SetDepthBias(depthBias);
    for (const SojSurface& surface : model->GetSurfaces()) {
        const SojObject* material = nullptr;
        const Texture* texture = nullptr;
        const Texture* detail = nullptr;
        MaterialState* state = nullptr;
        if (surface.materialIndex >= 0 &&
            static_cast<std::size_t>(surface.materialIndex) < model->GetObjects().size()) {
            const std::size_t index = static_cast<std::size_t>(surface.materialIndex);
            material = &model->GetObjects()[index];
            texture = textures[index];
            detail = detailTextures[index];
            state = &materialStates[index];
        }
        renderer->DrawIndexedSurface(surface, material, texture, detail, matrixPalette,
            state != nullptr ? state->textureU : 0, state != nullptr ? state->textureV : 0,
            state != nullptr ? state->intensity : 0, externalTransformEnabled,
            state != nullptr ? state->blendMode : 0xffffffffU);
        if (material != nullptr && state != nullptr) {
            UpdateMaterial(*state, *material, texture);
        }
    }
    renderer->SetTexture(nullptr);
    renderer->SetDetailTexture(nullptr);
    renderer->SetDepthBias(0);
    renderer->SetLightingEnabled(true);
    renderer->SetAmbientLightOnly(false);
    renderer->SetMinimumIntensity(previousMinimum);
    renderer->SetObjectIntensity(previousObject);
}

void Object::RenderSecondaryStreams()
{
    if (model == nullptr) {
        return;
    }
    const Fixed previousMinimum = renderer->GetMinimumIntensity();
    const Fixed previousObject = renderer->GetObjectIntensity();
    renderer->SetModelMatrix(modelMatrix);
    if (animation != nullptr) {
        UpdateMatrixPalette();
    }
    renderer->SetObjectIntensity(objectIntensity);
    renderer->SetLightingEnabled(lightingEnabled);
    renderer->SetDepthTestEnabled(true);
    renderer->SetAmbientLightOnly(ambientLightOnly);
    renderer->SetDepthBias(depthBias);
    for (const SojSurface& surface : model->GetSurfaces()) {
        const SojObject* material = nullptr;
        const Texture* texture = nullptr;
        const Texture* detail = nullptr;
        MaterialState* state = nullptr;
        if (surface.materialIndex >= 0 &&
            static_cast<std::size_t>(surface.materialIndex) < model->GetObjects().size()) {
            const std::size_t index = static_cast<std::size_t>(surface.materialIndex);
            material = &model->GetObjects()[index];
            texture = textures[index];
            detail = detailTextures[index];
            state = &materialStates[index];
            renderer->SetMaterialLighting(material->directionalScale, material->ambientIntensity);
            renderer->SetCullMode(externalTransformEnabled ? 0 : material->cullMode);
            renderer->SetTexture(texture);
            renderer->SetDetailTexture(detail);
            renderer->SetTextureCoordinateMode(material->textureCoordinateMode);
            renderer->SetBlendMode(materialStates[index].blendMode);
            renderer->SetDepthWriteEnabled(materialStates[index].blendMode == 0);
            renderer->SetMaterialLighting(material->directionalScale, material->ambientIntensity,
                objectIntensity, state->intensity, renderer->GetMinimumIntensity());
            if (texture == nullptr) {
                renderer->SetFlatColor(material->color);
            }
            if (texture != nullptr) {
                renderer->SetTextureOffset(state->textureU, state->textureV);
            }
            UpdateMaterial(*state, *material, texture);
        }
        if (secondaryVertices != nullptr) {
            renderer->DrawIndexedTextured(surface.vertices, *secondaryVertices, surface.indices,
                surface.primitiveType, 0, surface.primitiveCount, 0, matrixPalette);
        } else {
            renderer->DrawIndexedSurface(surface, nullptr, nullptr, nullptr, matrixPalette);
        }
    }
    renderer->SetTexture(nullptr);
    renderer->SetDetailTexture(nullptr);
    renderer->SetDepthBias(0);
    renderer->SetLightingEnabled(true);
    renderer->SetAmbientLightOnly(false);
    renderer->SetDepthWriteEnabled(true);
    renderer->SetMinimumIntensity(previousMinimum);
    renderer->SetObjectIntensity(previousObject);
}

void Object::RenderWireframe()
{
    if (model == nullptr) {
        return;
    }
    if (animation != nullptr) {
        UpdateMatrixPalette();
    } else {
        renderer->SetModelMatrix(Multiply(modelMatrix, secondaryTransform));
    }
    renderer->SetLightingEnabled(false);
    renderer->SetDepthTestEnabled(true);
    renderer->SetDepthWriteEnabled(false);
    renderer->SetTexture(nullptr);
    renderer->SetFlatColor(0);
    renderer->SetBlendMode(0);
    for (const SojSurface& surface : model->GetSurfaces()) {
        renderer->DrawIndexedSurface(surface, nullptr, nullptr, nullptr, matrixPalette);
    }
    renderer->SetLightingEnabled(true);
    renderer->SetDepthWriteEnabled(true);
    renderer->SetBlendMode(0);
}

bool Object::HasTransparency() const
{
    if (model == nullptr) {
        return false;
    }
    for (std::size_t index = 0; index < materialStates.size(); ++index) {
        if (materialStates[index].blendMode != 0 || detailTextures[index] != nullptr) {
            return true;
        }
    }
    return false;
}

const SojSurface* Object::GetSurface(uint32_t index) const
{
    return model != nullptr && index < model->GetSurfaces().size()
        ? &model->GetSurfaces()[index] : nullptr;
}

uint32_t Object::GetVertexCount() const
{
    uint32_t count = 0;
    if (model != nullptr) {
        for (const SojSurface& surface : model->GetSurfaces()) {
            count += surface.vertices.vertexCount;
        }
    }
    return count;
}

uint32_t Object::GetTriangleCount() const
{
    uint32_t count = 0;
    if (model != nullptr) {
        for (const SojSurface& surface : model->GetSurfaces()) {
            count += surface.primitiveCount;
        }
    }
    return count;
}

Fixed Object::GetCameraDepth() const
{
    const Vec3 center = ShiftRight(Add(worldBounds.minimum, worldBounds.maximum), 1);
    const Matrix4& view = renderer->GetViewMatrix();
    return AddFixed(AddFixed(AddFixed(FixedMultiply(view.values[2], center.x),
        FixedMultiply(view.values[6], center.y)), FixedMultiply(view.values[10], center.z)),
        view.values[14]);
}

const ObjectBounds& Object::GetPrimaryBounds() const { return primaryBounds; }
const ObjectBounds& Object::GetSecondaryBounds() const { return secondaryBounds; }
const ObjectBounds& Object::GetWorldBounds() const { return worldBounds; }
const std::vector<Matrix4>& Object::GetMatrixPalette() const { return matrixPalette; }
const ObjectRes* Object::GetModel() const { return model; }
const Animation* Object::GetAnimation() const { return animation; }
int32_t Object::GetAnimationTime() const { return animation != nullptr ? animationTime : 0; }
int32_t Object::GetStoredAnimationTime() const { return animationTime; }
int32_t Object::GetAnimationDirection() const { return animationDirection; }
int32_t Object::GetAnimationSpeed() const { return animationSpeed; }
int32_t Object::GetAnimationLoopState() const { return loopAnimation; }
int32_t Object::GetAnimationPauseState() const { return animationPaused; }
bool Object::IsAnimationLooping() const { return loopAnimation != 0; }
bool Object::IsAnimationPaused() const { return animationPaused != 0; }
const Vec3& Object::GetPosition() const { return position; }
const Vec3& Object::GetAxisX() const { return axisX; }
const Vec3& Object::GetAxisY() const { return axisY; }
const Vec3& Object::GetAxisZ() const { return axisZ; }
Fixed Object::GetObjectIntensity() const { return objectIntensity; }
Fixed Object::GetDepthBias() const { return depthBias; }
bool Object::IsLightingEnabled() const { return lightingEnabled; }
bool Object::IsAmbientLightOnly() const { return ambientLightOnly; }
bool Object::IsExternalTransformEnabled() const { return externalTransformEnabled; }
std::array<Fixed, 4> Object::GetMaterialIntensityState(uint32_t material) const
{
    if (material >= materialStates.size()) {
        return {0x1999, fixedOne, 0x1999, 0};
    }
    const MaterialState& state = materialStates[material];
    return {state.minimumIntensity, state.maximumIntensity, state.intensity,
            state.intensitySpeed};
}
uint32_t Object::GetMaterialBlendMode(uint32_t material) const
{
    return material < materialStates.size() ? materialStates[material].blendMode : 0;
}
const Texture* Object::GetMaterialTexture(uint32_t material) const
{
    return material < textures.size() ? textures[material] : nullptr;
}
std::array<Fixed, 4> Object::GetMaterialTextureState(uint32_t material) const
{
    if (material >= materialStates.size()) {
        return {};
    }
    const MaterialState& state = materialStates[material];
    return {state.textureU, state.textureV, state.textureScrollU, state.textureScrollV};
}
ObjectRenderMode Object::GetRenderMode() const { return renderMode; }
ObjectRenderMode Object::GetRenderCallbackMode() const { return renderCallbackMode; }

} // namespace soft3d
