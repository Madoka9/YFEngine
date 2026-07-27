#pragma once

#include "MeshDefinitions.h"
#include "../Engine/Rendering/Core/Rendering.h"

class FMesh : public IRenderingInterface
{
public:
    FMesh();
    virtual void Init() override;
    virtual void Draw(float DeltaTime) override;
    virtual void BuildMesh(const FMeshRenderingData& InRenderingData);
    static FMesh* Create(const FMeshRenderingData& InRenderingData);

    D3D12_VERTEX_BUFFER_VIEW GetVertexBufferView();
    D3D12_INDEX_BUFFER_VIEW GetIndexBufferView();
protected:
    //CPU Buffer
    ComPtr<ID3DBlob> CPUVertexBuffer;
    ComPtr<ID3DBlob> CPUIndexBuffer;

    //上传缓冲区 TempBuffer
    ComPtr<ID3D12Resource> VertexTempBuffer;
    ComPtr<ID3D12Resource> IndexTempBuffer;

    //GPU Buffer
    ComPtr<ID3D12Resource> GPUVertexBuffer;
    ComPtr<ID3D12Resource> GPUIndexBuffer;

private:
    UINT VertexSizeInBytes;
    UINT VertexStrideInBytes;

    UINT IndexSizeInBytes;
    DXGI_FORMAT IndexFormat;
    UINT VertexCount;
    UINT IndexCount;
};
