struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float2 TexCoords : TEXCOORD;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    float3 normal = normalize(input.Normal);
    //set a ddirection for light (sun)
    float3 lightDir = normalize(float3(0.7, -0.8, 0.2));
    float3 lightColour = float3(1.0f, 1.0f, 1.0f);
    
    float diff = saturate(dot(normal, (-lightDir)));
    
    float3 sandColour = float3(1.00, 0.968, 0.620);
    float3 fColour = sandColour * diff * lightColour.xyz;
    
    return float4(fColour, 1.0);
    

}


