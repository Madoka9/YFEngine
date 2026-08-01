#pragma once
#if defined(_WIN32)
#include "../../Core/Engine.h"
#include "../../Rendering/Core/D3D12RenderDeviceProvider.h"

class FWindowsEngine : public FEngine, public ID3D12RenderDeviceProvider
{
    friend struct IRenderingInterface;
public:
    FWindowsEngine();
    ~FWindowsEngine();

    // 直接返回引擎持有的 D3D12 设备/命令列表指针，避免上层动态类型判断
    ID3D12Device* GetD3DDevice() const override { return D3DDevice.Get(); }
    ID3D12GraphicsCommandList* GetD3DCommandList() const override { return D3DCommandList.Get(); }
    ID3D12CommandAllocator* GetD3DCommandAllocator() const override{return D3DCommandAllocator.Get();};
    // 把 Windows 实现里的具体数值暴露到平台无关的 FEngine 接口
    UINT GetSwapChainBufferCount() const override { return GetBackBufferCount(); }
    UINT GetRenderSampleCount() const override { return GetDXGISampleCount(); }
    UINT GetRenderSampleQuality() const override { return GetDXGISampleQuality(); }

    /* 把 DXGI 的渲染目标/深度模板格式以 UINT 形式暴露到平台无关接口 */
    UINT GetBackBufferFormat() const override { return static_cast<UINT>(BackBufferFormat); }
    UINT GetDepthStencilFormat() const override { return static_cast<UINT>(DepthStencilFormat); }
    
    int PreInit(const FWinMainCommandParameters& InParameters) override;
    int Init(const FWinMainCommandParameters& InParameters) override;
    int PostInit() override;
    void Tick(float DeltaTime) override;
    int PreExit() override;
    int Exit() override;
    int PostExit() override;

    ID3D12Resource* GetCurrentSwapBuffer() const
    {
        return SwapChainBuffers[CurrentBufferIndex].Get();
    };
    D3D12_CPU_DESCRIPTOR_HANDLE GetCurrentSwapBufferView() const
    {
        return CD3DX12_CPU_DESCRIPTOR_HANDLE(RTVDescriptorHeap->GetCPUDescriptorHandleForHeapStart(), CurrentBufferIndex, RTVHeapIncrementSize);
    };
    D3D12_CPU_DESCRIPTOR_HANDLE GetCurrentDepthStencilBufferView() const
    {
        return DSVDescriptorHeap->GetCPUDescriptorHandleForHeapStart();
    };
    UINT GetBackBufferCount() const {return  SwapChainBuffers.size();};
    UINT GetDXGISampleCount() const {return bEnableMSAA4x ? 4 : 1 ;};
    UINT GetDXGISampleQuality() const {return bEnableMSAA4x ? MSAA4xNumQualityLevels - 1 : 0;};

protected:
    void WaitForGPUCommandQueueComplete();
private:
    bool InitWindows(const FWinMainCommandParameters& InParameters);
    bool InitDirect3D();
    bool PostInitDirect3D();
    void InitViewport();

protected:
    UINT64 CurrentFenceIndex;
    int CurrentBufferIndex;
    //显卡适配器工厂
    ComPtr<IDXGIFactory4> DXGIFactory = nullptr;
    //GPU 设备（Device）
    ComPtr<ID3D12Device> D3DDevice = nullptr;
    //CPU - GPU 同步围栏
    ComPtr<ID3D12Fence> D3DFence = nullptr;

    //命令队列
    ComPtr<ID3D12CommandQueue> D3DCommandQueue = nullptr;
    //命令分配器
    ComPtr<ID3D12CommandAllocator> D3DCommandAllocator = nullptr;
    //命令列表
    ComPtr<ID3D12GraphicsCommandList> D3DCommandList = nullptr;
    
    ComPtr<IDXGISwapChain> SwapChain = nullptr;

    ComPtr<ID3D12DescriptorHeap> RTVDescriptorHeap = nullptr;
    ComPtr<ID3D12DescriptorHeap> DSVDescriptorHeap = nullptr;

    vector<ComPtr<ID3D12Resource>> SwapChainBuffers;
    ComPtr<ID3D12Resource> DepthStencilBuffer = nullptr;

    //Viewport
    D3D12_VIEWPORT ViewportInfo;
    D3D12_RECT ScissorRect;
protected:
    HWND MainWindowsHandle = nullptr;
    UINT MSAA4xNumQualityLevels;
    UINT RTVHeapIncrementSize;
    bool bEnableMSAA4x;
    DXGI_FORMAT BackBufferFormat;
    DXGI_FORMAT DepthStencilFormat;

    HANDLE FenceEvent = nullptr;
};
#endif
