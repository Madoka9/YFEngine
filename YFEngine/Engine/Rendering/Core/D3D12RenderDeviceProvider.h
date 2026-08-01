#pragma once
#include <d3d12.h>

/* 供渲染层获取 D3D12 设备/命令列表的平台接口，仅由 D3D12 引擎实现 */
struct ID3D12RenderDeviceProvider
{
    virtual ~ID3D12RenderDeviceProvider() = default;

    virtual ID3D12Device* GetD3DDevice() const = 0;
    virtual ID3D12GraphicsCommandList* GetD3DCommandList() const = 0;
    virtual ID3D12CommandAllocator* GetD3DCommandAllocator() const;
};
