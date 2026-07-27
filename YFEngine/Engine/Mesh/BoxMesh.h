#pragma once
#include "Core/Mesh.h"

class FBoxMesh : public FMesh
{
public:
    FBoxMesh();
    virtual void Init() override;
    virtual void Draw(float DeltaTime) override;
    void BuildMesh(const FMeshRenderingData& InRenderingData) override;

    static FBoxMesh* Create();
};
