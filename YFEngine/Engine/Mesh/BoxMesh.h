#pragma once
#include "Core/Mesh.h"

class FBoxMesh : public FMesh
{
public:
    FBoxMesh();
    virtual void Init() override;
    virtual void PreDraw(float DeltaTime) override;
    virtual void Draw(float DeltaTime) override;
    virtual void PostDraw(float DeltaTime) override;
    void BuildMesh(const FMeshRenderingData& InRenderingData) override;
    static FMesh* Create();
};
