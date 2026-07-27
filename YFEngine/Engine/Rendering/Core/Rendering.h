#pragma once

//class FWindowsEngine;
#include "../../Platform/Windows/WindowsEngine.h"
#include "../Engine/Core/Engine.h"



struct IRenderingInterface
{
    //friend class FEngine;
    friend class FWindowsEngine;
public:
    IRenderingInterface();
    virtual ~IRenderingInterface();

    virtual void Init();
    virtual void Draw(float DeltaTime);
    
    bool operator==(const IRenderingInterface& other) const
    {
        return guid_equal(&Guid, &other.Guid);
    };

    
    simple_c_guid GetGUID(){return Guid;};
protected:
    //发送CPU数据到GPU
    ComPtr<ID3D12Resource> ConstructDefaultBuffer(ComPtr<ID3D12Resource>& OutTempBuffer, const void* InData, UINT64 InDataSize);    
protected:
    ComPtr<ID3D12Device> GetD3DDevice()
    {
        if(FWindowsEngine* WindowsEngine = dynamic_cast<FWindowsEngine*>(Engine))
        {
            return WindowsEngine->D3DDevice;
        }
        return nullptr;
    };
    ComPtr<ID3D12GraphicsCommandList> GetD3DCommandList()
    {
        if(FWindowsEngine* WindowsEngine = dynamic_cast<FWindowsEngine*>(Engine))
        {
            return WindowsEngine->D3DCommandList;
        };
        return nullptr;
    };
private:
    static vector<IRenderingInterface*> RenderingInterfaces;
    simple_c_guid Guid;
};


