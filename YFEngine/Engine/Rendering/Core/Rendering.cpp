#include "Rendering.h"

vector<IRenderingInterface*> IRenderingInterface::RenderingInterfaces;

IRenderingInterface::IRenderingInterface()
{
    create_guid(&Guid);
    RenderingInterfaces.push_back(this);
}


IRenderingInterface::~IRenderingInterface()
{
    for(vector<IRenderingInterface*>::const_iterator it = RenderingInterfaces.begin(); it != RenderingInterfaces.end(); it++)
    {
        if (*it == this)
        {
            RenderingInterfaces.erase(it);
            break;
        }
    }
}

void IRenderingInterface::Init()
{
}

void IRenderingInterface::PreDraw(float DeltaTime)
{
    GetD3DCommandList()->Reset(GetD3DCommandAllocator(), nullptr);
}

void IRenderingInterface::Draw(float DeltaTime)
{
    
}

void IRenderingInterface::PostDraw(float DeltaTime)
{
}

ComPtr<ID3D12Resource> IRenderingInterface::ConstructDefaultBuffer(ComPtr<ID3D12Resource>& OutTempBuffer,
                                                                   const void* InData, UINT64 InDataSize)
{
    
    // GPU BUffer
    ComPtr<ID3D12Resource> Buffer;
    {
        CD3DX12_RESOURCE_DESC Desc = CD3DX12_RESOURCE_DESC::Buffer(InDataSize);
        CD3DX12_HEAP_PROPERTIES Properties = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
        ANALYSIS_HRESULT(GetD3DDevice()->CreateCommittedResource(
            &Properties,
            D3D12_HEAP_FLAG_NONE,
            &Desc,
            D3D12_RESOURCE_STATE_COMMON,
            nullptr,
            IID_PPV_ARGS(&Buffer)
            ));
    }

    //Temp Buffer
    {
        CD3DX12_RESOURCE_DESC Desc = CD3DX12_RESOURCE_DESC::Buffer(InDataSize);
        CD3DX12_HEAP_PROPERTIES Properties = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
        ANALYSIS_HRESULT(GetD3DDevice()->CreateCommittedResource(
            &Properties,
            D3D12_HEAP_FLAG_NONE,
            &Desc,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(&OutTempBuffer)
            ));
    }

    D3D12_SUBRESOURCE_DATA SubResourceData;
    SubResourceData.pData = InData;
    SubResourceData.RowPitch = InDataSize;
    SubResourceData.SlicePitch = SubResourceData.RowPitch;

    //Read  Copy 
    {
        CD3DX12_RESOURCE_BARRIER ResourceBarrier = CD3DX12_RESOURCE_BARRIER::Transition(
           Buffer.Get(),
           D3D12_RESOURCE_STATE_COMMON,
           D3D12_RESOURCE_STATE_COPY_DEST);
        GetD3DCommandList()->ResourceBarrier(1, &ResourceBarrier);
    }
    
    UpdateSubresources<1>(
        GetD3DCommandList(),
        Buffer.Get(),
        OutTempBuffer.Get(),
        0,
        0,
        1,
        &SubResourceData);

    //End Copy
    {
        CD3DX12_RESOURCE_BARRIER ResourceBarrier = CD3DX12_RESOURCE_BARRIER::Transition(
           Buffer.Get(),
           D3D12_RESOURCE_STATE_COPY_DEST,
           D3D12_RESOURCE_STATE_GENERIC_READ);
        GetD3DCommandList()->ResourceBarrier(1, &ResourceBarrier);
    }
    return Buffer;
}

FRenderingResourceUpdate::FRenderingResourceUpdate()
    :bInitialized(false)
{
}

FRenderingResourceUpdate::FRenderingResourceUpdate(ID3D12Device* InDevice, UINT InElementSize, UINT InElementCount)
{
    Init(InDevice, InElementSize, InElementCount);
}

FRenderingResourceUpdate::~FRenderingResourceUpdate()
{
    if(UploadBuffer)
    {
        UploadBuffer->Unmap(0, nullptr);
        UploadBuffer = nullptr;
        bInitialized = false;
    }
}

void FRenderingResourceUpdate::Init(ID3D12Device* InDevice, UINT InElementSize, UINT InElementCount)
{
    assert(InDevice);
    ElementSize = InElementSize;
    CD3DX12_HEAP_PROPERTIES HeapProperties = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    CD3DX12_RESOURCE_DESC Desc = CD3DX12_RESOURCE_DESC::Buffer(InElementSize * InElementCount);
    ANALYSIS_HRESULT(InDevice->CreateCommittedResource(
        &HeapProperties,
        D3D12_HEAP_FLAG_NONE,
        &Desc,
        D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr,
        IID_PPV_ARGS(&UploadBuffer)
        ));

    ANALYSIS_HRESULT(UploadBuffer->Map(0, nullptr, reinterpret_cast<void**>(&Data)));
    bInitialized = true;
}

void FRenderingResourceUpdate::Update(int Index, const void* InData)
{
    if (!bInitialized)
    {
        EG_LOG_WARNING("Trying to update RenderingResource, but Rendering resource is not initialized");
        return;
    }
    memcpy(&Data[Index * ElementSize], InData, ElementSize);
}

UINT FRenderingResourceUpdate::ConvertToConstantBufferByteSize(UINT InTypeSize)
{
    return (InTypeSize + 255)&~255;
}
