#pragma once
#include "CommandParameters.h"

/* 仅前向声明渲染设备提供者接口，FEngine 不依赖 D3D12 类型 */
struct ID3D12RenderDeviceProvider;

class FEngine
{
public:
    FEngine();
    virtual ~FEngine() = default;

    ID3D12RenderDeviceProvider* GetD3D12RenderDeviceProvider() const
    {
        return D3D12RenderDeviceProvider;
    }

    /* 平台无关的交换链/采样参数接口，具体数值由各平台引擎实现 */
    virtual UINT GetSwapChainBufferCount() const { return 0; }
    virtual UINT GetRenderSampleCount() const { return 1; }
    virtual UINT GetRenderSampleQuality() const { return 0; }

    /* 平台无关的渲染目标格式查询，具体值由各平台引擎以自身格式编码返回 */
    virtual UINT GetBackBufferFormat() const { return 0; }
    /* 平台无关的深度模板格式查询，具体值由各平台引擎以自身格式编码返回 */
    virtual UINT GetDepthStencilFormat() const { return 0; }

    //============================Engine Init============================
    virtual int PreInit(
#if defined(_WIN32)
    const FWinMainCommandParameters& InParameters
#endif
        ) = 0;
    virtual int Init(
#if defined(_WIN32)
    const FWinMainCommandParameters& InParameters
#endif
    ) = 0;
    virtual int PostInit() = 0;

    //============================Engine Render============================
    virtual void Tick(float DeltaTime) = 0;

    //============================Engine Exit============================
    virtual int PreExit() = 0;
    virtual int Exit() = 0;
    virtual int PostExit() = 0;

protected:
    void SetD3D12RenderDeviceProvider(ID3D12RenderDeviceProvider* InProvider)
    {
        D3D12RenderDeviceProvider = InProvider;
    }

private:
    ID3D12RenderDeviceProvider* D3D12RenderDeviceProvider = nullptr;
};
