cbuffer MatrixBuffer : register(b0)
{
    float4x4 W;
    float4x4 VP;
};

struct VS_INPUT
{
    float3 Pos : POSITION;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
};

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float2 TexCoords : TEXCOORD;
};

PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output;

    float4 worldPos = mul(float4(input.Pos, 1.0f), W);
    output.Pos = mul(worldPos, VP);

    output.TexCoords = input.TexCoords;
    output.Normal = mul(input.Normal, (float3x3)W);
    
    return output;
}