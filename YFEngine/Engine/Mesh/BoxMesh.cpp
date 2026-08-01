#include "BoxMesh.h"

FBoxMesh::FBoxMesh(): FMesh()
{

}

void FBoxMesh::Init()
{
    FMesh::Init();
}

void FBoxMesh::PreDraw(float DeltaTime)
{
    FMesh::PreDraw(DeltaTime);
}

void FBoxMesh::Draw(float DeltaTime)
{
    FMesh::Draw(DeltaTime);
}

void FBoxMesh::PostDraw(float DeltaTime)
{
    FMesh::PostDraw(DeltaTime);
}

void FBoxMesh::BuildMesh(const FMeshRenderingData& InRenderingData)
{
    FMesh::BuildMesh(InRenderingData);
}

FMesh* FBoxMesh::Create()
{
    constexpr float S = 1.0f;
    const DirectX::XMFLOAT4 White = DirectX::XMFLOAT4(1, 1, 1, 1);

    FMeshRenderingData Data;

    // 24 vertices: 6 faces x 4 vertices each
    Data.Vertices =
    {
        // Front (+Z)
        FVertex({-S, -S,  S}, { 0,  0,  1}, {0, 1}, White),
        FVertex({ S, -S,  S}, { 0,  0,  1}, {1, 1}, White),
        FVertex({ S,  S,  S}, { 0,  0,  1}, {1, 0}, White),
        FVertex({-S,  S,  S}, { 0,  0,  1}, {0, 0}, White),

        // Back (-Z)
        FVertex({ S, -S, -S}, { 0,  0, -1}, {0, 1}, White),
        FVertex({-S, -S, -S}, { 0,  0, -1}, {1, 1}, White),
        FVertex({-S,  S, -S}, { 0,  0, -1}, {1, 0}, White),
        FVertex({ S,  S, -S}, { 0,  0, -1}, {0, 0}, White),

        // Left (-X)
        FVertex({-S, -S, -S}, {-1,  0,  0}, {0, 1}, White),
        FVertex({-S, -S,  S}, {-1,  0,  0}, {1, 1}, White),
        FVertex({-S,  S,  S}, {-1,  0,  0}, {1, 0}, White),
        FVertex({-S,  S, -S}, {-1,  0,  0}, {0, 0}, White),

        // Right (+X)
        FVertex({ S, -S,  S}, { 1,  0,  0}, {0, 1}, White),
        FVertex({ S, -S, -S}, { 1,  0,  0}, {1, 1}, White),
        FVertex({ S,  S, -S}, { 1,  0,  0}, {1, 0}, White),
        FVertex({ S,  S,  S}, { 1,  0,  0}, {0, 0}, White),

        // Top (+Y)
        FVertex({-S,  S,  S}, { 0,  1,  0}, {0, 1}, White),
        FVertex({ S,  S,  S}, { 0,  1,  0}, {1, 1}, White),
        FVertex({ S,  S, -S}, { 0,  1,  0}, {1, 0}, White),
        FVertex({-S,  S, -S}, { 0,  1,  0}, {0, 0}, White),

        // Bottom (-Y)
        FVertex({-S, -S, -S}, { 0, -1,  0}, {0, 1}, White),
        FVertex({ S, -S, -S}, { 0, -1,  0}, {1, 1}, White),
        FVertex({ S, -S,  S}, { 0, -1,  0}, {1, 0}, White),
        FVertex({-S, -S,  S}, { 0, -1,  0}, {0, 0}, White),
    };

    // 36 indices: 6 faces x 6 indices each (2 triangles)
    Data.Indices =
    {
        0, 1, 2,  0, 2, 3,       // Front
        4, 5, 6,  4, 6, 7,       // Back
        8, 9,10,  8,10,11,       // Left
        12,13,14, 12,14,15,      // Right
        16,17,18, 16,18,19,      // Top
        20,21,22, 20,22,23,      // Bottom
    };


    FMesh* BoxMesh = FMesh::Create(Data);
    return BoxMesh;
}
