cbuffer ConstantBuffer : register(b0) //b0 -> b14
{
    float4x4 gWorldViewProj;
}
struct VertexIn
{
    float3 Position : POSITION;
    float4 Color : COLOR;
};
struct VertexOut
{
    float4 Position : SV_POSITION;
    float4 Color : COLOR;
};
VertexOut VSMain(VertexIn vIn)
{
    VertexOut vOut;
    vOut.Position = mul(float4(vIn.Position, 1.0), gWorldViewProj);
    vOut.Color = vIn.Color;

    return vOut;
}

float4 PSMain(VertexOut vOut) : SV_TARGET
{
    return vOut.Color;
}
