#pragma once

#include "../../../EngineMinimal.h"
#include "../../Core/Engine.h"
#include "D3D12RenderDeviceProvider.h"



struct IRenderingInterface
{
    friend class FWindowsEngine;
public:
    IRenderingInterface();
    virtual ~IRenderingInterface();

    virtual void Init();
    virtual void PreDraw(float DeltaTime);
    virtual void Draw(float DeltaTime);
    virtual void PostDraw(float DeltaTime);
    
    bool operator==(const IRenderingInterface& other) const
    {
        return guid_equal(&Guid, &other.Guid);
    };

    
    simple_c_guid GetGUID(){return Guid;};
protected:
    //发送CPU数据到GPU
    ComPtr<ID3D12Resource> ConstructDefaultBuffer(ComPtr<ID3D12Resource>& OutTempBuffer, const void* InData, UINT64 InDataSize);    
protected:
    ID3D12Device* GetD3DDevice() const
    {
        if (const ID3D12RenderDeviceProvider* Provider =
            GetEngine() ? GetEngine()->GetD3D12RenderDeviceProvider() : nullptr)
        {
            return Provider->GetD3DDevice();
        }
        return nullptr;
    };
    ID3D12GraphicsCommandList* GetD3DCommandList() const
    {
        if (const ID3D12RenderDeviceProvider* Provider =
            GetEngine() ? GetEngine()->GetD3D12RenderDeviceProvider() : nullptr)
        {
            return Provider->GetD3DCommandList();
        }
        return nullptr;
    };
    ID3D12CommandAllocator* GetD3DCommandAllocator() const
    {
        if (const ID3D12RenderDeviceProvider* Provider =
            GetEngine() ? GetEngine()->GetD3D12RenderDeviceProvider() : nullptr)
        {
            return Provider->GetD3DCommandAllocator();
        }
        return nullptr;
    }
    FEngine* GetEngine() const {return Engine;};

    // 平台无关的交换链/采样参数查询，供渲染层直接使用
    UINT GetSwapChainBufferCount() const
    {
        if (FEngine* InEngine = GetEngine())
        {
            return InEngine->GetSwapChainBufferCount();
        }
        return 0;
    }
    UINT GetRenderSampleCount() const
    {
        if (FEngine* InEngine = GetEngine())
        {
            return InEngine->GetRenderSampleCount();
        }
        return 1;
    }
    UINT GetRenderSampleQuality() const
    {
        if (FEngine* InEngine = GetEngine())
        {
            return InEngine->GetRenderSampleQuality();
        }
        return 0;
    }
    UINT GetBackBufferFormat() const
    {
        if (FEngine* InEngine = GetEngine())
        {
            return InEngine->GetBackBufferFormat();
        }
        return 0;
    }
    UINT GetDepthStencilFormat() const
    {
        if (FEngine* InEngine = GetEngine())
        {
            return InEngine->GetDepthStencilFormat();
        }
        return 0;
    }
private:
    static vector<IRenderingInterface*> RenderingInterfaces;
    simple_c_guid Guid;
};


class FRenderingResourceUpdate : public enable_shared_from_this<FRenderingResourceUpdate>
{
public:
    
    FRenderingResourceUpdate();
    FRenderingResourceUpdate(ID3D12Device* InDevice, UINT InElementSize, UINT InElementCount);
    ~FRenderingResourceUpdate();

    void Init(ID3D12Device* InDevice, UINT InElementSize, UINT InElementCount);
    void Update(int Index, const void* InData);

    static UINT ConvertToConstantBufferByteSize(UINT InTypeSize);
    UINT GetConstantBufferByteSize() const {return ConvertToConstantBufferByteSize(ElementSize);};
    ID3D12Resource* GetUploadBuffer() const {return UploadBuffer.Get();};

private:
    ComPtr<ID3D12Resource> UploadBuffer;
    UINT ElementSize;
    BYTE* Data;
    bool bInitialized;
};
