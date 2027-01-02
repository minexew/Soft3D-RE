#pragma once

#include "soft3d/Raster.hpp"
#include "soft3d/s3dBase.hpp"

#include <array>
#include <vector>

namespace soft3d {

struct Viewport {
    int32_t left = 0;
    int32_t right = 0;
    int32_t top = 0;
    int32_t bottom = 0;
    int32_t halfWidth = 0;
    int32_t halfHeight = 0;
    Fixed halfWidthFixed = 0;
    Fixed halfHeightFixed = 0;
    Fixed centerXFixed = 0;
    Fixed centerYFixed = 0;

    void SetBounds(int32_t newLeft, int32_t newTop, uint32_t width, uint32_t height);
};

class Renderer : public s3dBase {
public:
    Renderer(int width, int height);

    void SetBackBufferPtr(uint32_t* address);
    void SetModelMatrix(const Matrix4& matrix);
    void SetViewMatrix(const Matrix4& matrix);
    void SetProjectionMatrix(const Matrix4& matrix);
    void SetViewport(const Viewport& viewport);
    void SetOrientation(int orientation);
    void SetCullMode(uint32_t mode);
    void SetBlendMode(uint32_t mode);
    void SetTexture(const Texture* texture);
    void SetDetailTexture(const Texture* texture);
    void SetTextureOffset(Fixed u, Fixed v);
    void SetTextureCoordinateMode(uint32_t mode);
    void SetDepthTestEnabled(bool enabled);
    void SetDepthWriteEnabled(bool enabled);
    void SetDepthBias(Fixed bias);
    void SetFlatColor(uint16_t color);
    void SetLightingEnabled(bool enabled);
    void SetAmbientLightOnly(bool enabled);
    void SetObjectIntensity(Fixed intensity);
    void SetMinimumIntensity(Fixed intensity);
    void SetMaterialLighting(Fixed directionalScale, Fixed ambient,
                             Fixed objectIntensity = 0, Fixed animatedIntensity = 0,
                             Fixed minimumIntensity = 0);
    void SetGlobalLightDirection(const Vec3& direction);
    void SetDirectionalLightScale(Fixed intensity);
    Fixed GetDirectionalLightScale() const;
    const Vec3& GetGlobalLightDirection() const;
    const Vec3& GetLightDirection() const { return lightDirection; }
    void SetFogEnabled(bool enabled);
    void SetFog(Fixed start, Fixed end, uint16_t color);
    BasicShader* GetActiveShader() const;

    void DrawSequential(const SojVertices& vertices, uint32_t primitiveType,
                        uint32_t firstVertex, uint32_t primitiveCount);
    void DrawIndexed(const SojVertices& vertices, const SojIndices& indices,
                     uint32_t primitiveType, uint32_t firstIndex, uint32_t primitiveCount,
                     uint32_t firstVertex = 0);
    void DrawIndexedTextured(const SojVertices& vertices, const SojIndices& indices,
                             uint32_t primitiveType, uint32_t firstIndex,
                             uint32_t primitiveCount, uint32_t firstVertex = 0);
    void DrawIndexedTextured(const SojVertices& vertices, const SojVertices& secondaryVertices,
                             const SojIndices& indices, uint32_t primitiveType,
                             uint32_t firstIndex, uint32_t primitiveCount,
                             uint32_t firstVertex = 0,
                             const std::vector<Matrix4>& matrixPalette = {});
    void DrawIndexedSurface(const SojSurface& surface, const SojObject* material,
                            const Texture* texture, const Texture* detailTexture,
                            const std::vector<Matrix4>& matrixPalette = {},
                            Fixed textureOffsetU = 0, Fixed textureOffsetV = 0,
                            Fixed materialIntensity = 0, bool cullingDisabled = false,
                            uint32_t materialBlendMode = 0xffffffffU);
    void RenderSprite(const Vec3& position, const ScreenRect* sourceRect, uint16_t color);
    void Clear(uint16_t color);
    void SelectShader(BasicShader* shader);
    void Present();

    bool ProjectPoint(const Vec3& point, Vec3& projected) const;
    uint16_t GetDepth(int32_t x, int32_t y) const;
    int GetWidth() const;
    int GetHeight() const;
    Fixed GetObjectIntensity() const;
    Fixed GetMinimumIntensity() const;
    const Matrix4& GetViewMatrix() const;
    const Matrix4& GetViewProjectionMatrix() const;
    const Matrix4& GetProjectionMatrix() const;
    const Viewport& GetViewport() const;
    Texture* GetCurrentTexture() const;
    Raster& GetRaster();

    struct Vertex {
        uint16_t clipFlags = 0;
        Vec3 camera;
        int32_t x = 0;
        int32_t y = 0;
        Fixed inverseDepth = 0;
        Fixed u = 0;
        Fixed v = 0;
        Fixed intensity = 0;
    };

private:
    friend struct RendererTestAccess;

    int width;
    int height;
    Matrix4 modelMatrix;
    Matrix4 viewMatrix;
    Matrix4 projectionMatrix;
    Matrix4 viewProjectionMatrix;
    Matrix4 modelViewMatrix;
    Viewport viewport;
    std::vector<Vertex> transformed;
    uint32_t cullMode = 2;
    uint32_t textureCoordinateMode = 0;
    Fixed textureOffsetU = 0;
    Fixed textureOffsetV = 0;
    const Texture* texture = nullptr;
    bool lightingEnabled = false;
    bool ambientLightOnly = false;
    Fixed directionalScale = 0x8000;
    Fixed ambientIntensity = 0;
    Fixed objectIntensity = 0;
    Fixed animatedIntensity = 0;
    Fixed minimumIntensity = 0;
    Vec3 lightDirection;
    Vec3 globalLightDirection = {0, 0, fixedOne};
    Fixed globalDirectionalScale = fixedOne;
    Raster raster;
    Texture frameTexture;

    void PrepareDrawState(uint32_t vertexFormat);
    void DrawIndexedBuffers(const SojVertices& vertices, const SojVertices* secondaryVertices,
                            const SojIndices& indices, uint32_t primitiveType,
                            uint32_t firstIndex, uint32_t primitiveCount,
                            uint32_t firstVertex, const std::vector<Matrix4>& matrixPalette = {});
    Vertex TransformVertex(const SojVertices& vertices, uint32_t index,
                           const std::vector<Matrix4>& matrixPalette,
                           const SojVertices* secondaryVertices = nullptr);
    void ProjectVertex(Vertex& vertex) const;
    std::vector<Vertex> ClipScreenEdges(const std::vector<Vertex>& polygon, uint16_t flags,
                                        std::vector<uint32_t>* stageOrder = nullptr);
    void ClipAndRasterizeTriangle(const Vertex& first, const Vertex& second,
                                  const Vertex& third);
    void RasterizePolygon(const std::vector<Vertex>& polygon, bool directTriangle);
};

} // namespace soft3d
