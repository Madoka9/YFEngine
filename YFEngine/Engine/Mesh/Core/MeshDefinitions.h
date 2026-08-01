#pragma once
#include "../EngineMinimal.h"
#include "../Engine/Math/EngineMath.h"
struct FVertex
{
    FVertex(const DirectX::XMFLOAT3& InPosition, const DirectX::XMFLOAT3& InNormal, const DirectX::XMFLOAT2& InUV, const DirectX::XMFLOAT4& InColor)
    :Position(InPosition), Color(InColor){}
    
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT4 Color;
};

struct FMeshRenderingData
{
    vector<FVertex> Vertices;
    vector<uint16_t> Indices;
};

struct FTransform
{
    FTransform()
        : WorldTrans(IdentityMatrix4x4())
    {}

    DirectX::XMFLOAT4X4 WorldTrans;

    static DirectX::XMFLOAT4X4 IdentityMatrix4x4()
    {
        return {
            1.f, 0.f, 0.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f
        };
    };
};
struct FObjectData
{
    FTransform Transform;
};