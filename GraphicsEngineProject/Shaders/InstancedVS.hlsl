cbuffer staticMeshBuffer : register(b0)
{
    float4x4 VP;
    float4x4 instances[1000];

};



struct VS_INPUT {
    float3 Pos : POSITION;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
};

struct PS_INPUT {
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
};

PS_INPUT VS(VS_INPUT input, uint instanceID : SV_InstanceID)
{
    PS_INPUT output;

    float4x4 W = instances[instanceID];
    
    output.Pos = mul(float4(input.Pos, 1.0f), W);
    output.Pos = mul(output.Pos, VP);
    
    
    output.Normal = mul(input.Normal, (float3x3) W);
    output.Tangent = mul(input.Tangent, (float3x3) W);
    
    
    
    output.TexCoords = input.TexCoords;
    return output;
}