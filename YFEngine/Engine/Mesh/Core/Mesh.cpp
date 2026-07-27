#include "Mesh.h"

FMesh::FMesh()
    :VertexSizeInBytes(0),VertexStrideInBytes(0),IndexSizeInBytes(0),IndexFormat(DXGI_FORMAT_R16_UINT),VertexCount(0),IndexCount(0)
{
    
}

void FMesh::Init()
{
    IRenderingInterface::Init();
}

void FMesh::Draw(float DeltaTime)
{
    IRenderingInterface::Draw(DeltaTime);
    D3D12_VERTEX_BUFFER_VIEW VertexBufferView = GetVertexBufferView();
    D3D12_INDEX_BUFFER_VIEW IndexBufferView = GetIndexBufferView();
    GetD3DCommandList()->IASetVertexBuffers(
        0, /*起始输入槽0~15*/
        1,
        &VertexBufferView);
    GetD3DCommandList()->IASetIndexBuffer(&IndexBufferView);
    //GetD3DCommandList()->SetGraphicsRootSignature()
    GetD3DCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    GetD3DCommandList()->DrawIndexedInstanced(IndexCount,1, 0, 0, 0);
}

void FMesh::BuildMesh(const FMeshRenderingData& InRenderingData)
{
    VertexStrideInBytes = sizeof(FVertex);
    //IndexStrideInBytes = sizeof(uint16_t);
    VertexCount = InRenderingData.Vertices.size();
    IndexCount = InRenderingData.Indices.size();
    
    VertexSizeInBytes = VertexCount * VertexStrideInBytes;
    IndexSizeInBytes = IndexCount * sizeof(uint16_t);
    ANALYSIS_HRESULT(D3DCreateBlob(VertexSizeInBytes, &CPUVertexBuffer));
    ANALYSIS_HRESULT(D3DCreateBlob(IndexSizeInBytes, &CPUIndexBuffer));

    memcpy(CPUVertexBuffer->GetBufferPointer(), InRenderingData.Vertices.data(), VertexSizeInBytes);
    memcpy(CPUIndexBuffer->GetBufferPointer(), InRenderingData.Indices.data(), IndexSizeInBytes);

    GPUVertexBuffer = ConstructDefaultBuffer(VertexTempBuffer, InRenderingData.Vertices.data(), VertexSizeInBytes);
    GPUIndexBuffer = ConstructDefaultBuffer(IndexTempBuffer, InRenderingData.Indices.data(), IndexSizeInBytes);
}

FMesh* FMesh::Create(const FMeshRenderingData& InRenderingData)
{
    FMesh *mesh = new FMesh();
    mesh->BuildMesh(InRenderingData);
    return mesh;
}

D3D12_VERTEX_BUFFER_VIEW FMesh::GetVertexBufferView()
{
    D3D12_VERTEX_BUFFER_VIEW VertexBufferView;
    VertexBufferView.BufferLocation = GPUVertexBuffer->GetGPUVirtualAddress();
    VertexBufferView.SizeInBytes = VertexSizeInBytes;
    VertexBufferView.StrideInBytes = VertexStrideInBytes;
    
    return VertexBufferView;
}

D3D12_INDEX_BUFFER_VIEW FMesh::GetIndexBufferView()
{
    D3D12_INDEX_BUFFER_VIEW IndexBufferView;
    IndexBufferView.BufferLocation = GPUIndexBuffer->GetGPUVirtualAddress();
    IndexBufferView.SizeInBytes = IndexSizeInBytes;
    IndexBufferView.Format = IndexFormat;
    return IndexBufferView;
}

