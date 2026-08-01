#include "Mesh.h"

FMesh::FMesh()
    :VertexSizeInBytes(0),VertexStrideInBytes(0),IndexSizeInBytes(0),IndexFormat(DXGI_FORMAT_R16_UINT),VertexCount(0),IndexCount(0)
{
    
}

void FMesh::Init()
{
    IRenderingInterface::Init();
}

void FMesh::PreDraw(float DeltaTime)
{
    GetD3DCommandList()->Reset(GetD3DCommandAllocator(), PipelineStatePSO.Get());
}

void FMesh::Draw(float DeltaTime)
{
    ID3D12DescriptorHeap* DescriptorHeaps[] = {CBVHeap.Get()};
    GetD3DCommandList()->SetDescriptorHeaps(_countof(DescriptorHeaps), DescriptorHeaps);
    GetD3DCommandList()->SetGraphicsRootSignature(RootSignature.Get());
    D3D12_VERTEX_BUFFER_VIEW VertexBufferView = GetVertexBufferView();
    D3D12_INDEX_BUFFER_VIEW IndexBufferView = GetIndexBufferView();
    GetD3DCommandList()->IASetVertexBuffers(
        0, /*起始输入槽0~15*/
        1,
        &VertexBufferView);
    GetD3DCommandList()->IASetIndexBuffer(&IndexBufferView);
    //GetD3DCommandList()->SetGraphicsRootSignature()
    GetD3DCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    GetD3DCommandList()->SetGraphicsRootDescriptorTable(0, CBVHeap->GetGPUDescriptorHandleForHeapStart());
    GetD3DCommandList()->DrawIndexedInstanced(IndexCount,1, 0, 0, 0);
}

void FMesh::PostDraw(float DeltaTime)
{
}

void FMesh::BuildMesh(const FMeshRenderingData& InRenderingData)
{
    // Build Constant Buffer
    {
        D3D12_DESCRIPTOR_HEAP_DESC CBVHeapDesc = {};
        CBVHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
        CBVHeapDesc.NumDescriptors = 2;
        CBVHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        CBVHeapDesc.NodeMask = 0;
        GetD3DDevice()->CreateDescriptorHeap(&CBVHeapDesc, IID_PPV_ARGS(&CBVHeap));
    
        ObjectConstantsUpdate = make_shared<FRenderingResourceUpdate>(GetD3DDevice(), sizeof(FObjectData), 1);
        D3D12_GPU_VIRTUAL_ADDRESS ObAddr = ObjectConstantsUpdate.get()->GetUploadBuffer()->GetGPUVirtualAddress();
        D3D12_CONSTANT_BUFFER_VIEW_DESC CBVDesc;
        CBVDesc.BufferLocation = ObAddr;
        CBVDesc.SizeInBytes = ObjectConstantsUpdate->GetConstantBufferByteSize();
        GetD3DDevice()->CreateConstantBufferView(
            &CBVDesc,
            CBVHeap->GetCPUDescriptorHandleForHeapStart());
    }
    // Build Root signature
    {
        CD3DX12_ROOT_PARAMETER RootParam[1];
        CD3DX12_ROOT_SIGNATURE_DESC RootSignatureDesc(
            1,
            RootParam,
            0,
            nullptr,
            D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
            );
    
        CD3DX12_DESCRIPTOR_RANGE DescriptorRangeCBV;
        DescriptorRangeCBV.Init(D3D12_DESCRIPTOR_RANGE_TYPE_CBV, 1, 0);
        RootParam[0].InitAsDescriptorTable(1, &DescriptorRangeCBV);

        ComPtr<ID3DBlob> ErrorBlob;
        ComPtr<ID3DBlob> SerializeRootSignatureBlob;
        const HRESULT SerializeRootSignatureResult = D3D12SerializeRootSignature(
            &RootSignatureDesc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            &SerializeRootSignatureBlob,
            &ErrorBlob);

        ANALYSIS_ERROR_BLOB(SerializeRootSignatureResult, ErrorBlob);
        if (FAILED(SerializeRootSignatureResult))
        {
            throw std::exception("Failed to serialize root signature.");
        }
        GetD3DDevice()->CreateRootSignature(
            0,
            SerializeRootSignatureBlob->GetBufferPointer(),
            SerializeRootSignatureBlob->GetBufferSize(),
            IID_PPV_ARGS(&RootSignature));
    }
    // Build Shader
    {
        VertexShader.BuildShader(L"../YFEngine/Shaders/TestShader.hlsl", "VSMain", "vs_5_0");
        PixelShader.BuildShader(L"../YFEngine/Shaders/TestShader.hlsl", "PSMain", "ps_5_0");
        InputLayout = {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}

        };
    }
    // Build Mesh Data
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
    //PSO 流水线绑定
    {
        D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc;
        memset(&psoDesc, 0, sizeof(D3D12_GRAPHICS_PIPELINE_STATE_DESC));

        psoDesc.InputLayout.pInputElementDescs = InputLayout.data();
        psoDesc.InputLayout.NumElements = static_cast<UINT>(InputLayout.size());
        psoDesc.pRootSignature = RootSignature.Get();
        psoDesc.VS.pShaderBytecode = reinterpret_cast<BYTE*>(VertexShader.GetShaderCodePointer());
        psoDesc.VS.BytecodeLength = VertexShader.GetShaderCodeSize();
        psoDesc.PS.pShaderBytecode = reinterpret_cast<BYTE*>(PixelShader.GetShaderCodePointer());
        psoDesc.PS.BytecodeLength = PixelShader.GetShaderCodeSize();
        psoDesc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
        psoDesc.SampleMask = UINT_MAX;
        psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        psoDesc.NumRenderTargets = 1;
        psoDesc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
        psoDesc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
        psoDesc.SampleDesc.Count = GetEngine()->GetRenderSampleCount();
        psoDesc.SampleDesc.Quality = GetEngine()->GetRenderSampleQuality();
        psoDesc.RTVFormats[0] = static_cast<DXGI_FORMAT>(GetEngine()->GetBackBufferFormat());
        psoDesc.DSVFormat = static_cast<DXGI_FORMAT>(GetEngine()->GetDepthStencilFormat());
    
        ANALYSIS_HRESULT(GetD3DDevice()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&PipelineStatePSO)));
    }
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

