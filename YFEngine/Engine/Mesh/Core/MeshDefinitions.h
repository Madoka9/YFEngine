#pragma once
#include "../EngineMinimal.h"
#include "../Engine/Math/EngineMath.h"
struct FVertex
{
    FVertex(const DirectX::XMFLOAT3& InPosition, const DirectX::XMFLOAT3& InNormal, const DirectX::XMFLOAT2& InUV, const DirectX::XMFLOAT4& InColor)
    :Position(InPosition), Normal(InNormal),
      UV(InUV), Color(InColor){}
    
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT3 Normal;
    DirectX::XMFLOAT2 UV;
    DirectX::XMFLOAT4 Color;
};

struct FMeshRenderingData
{
    vector<FVertex> Vertices;
    vector<uint16_t> Indices;
};