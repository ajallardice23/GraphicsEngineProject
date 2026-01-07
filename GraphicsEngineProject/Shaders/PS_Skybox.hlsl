Texture2D tex : register(t0);
SamplerState samplerLinear : register(s0);

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float2 TexCoords : TEXCOORD;
};

/*float4 PS(PS_INPUT input) : SV_Target0
{
    float4 colour = tex.Sample(samplerLinear, input.TexCoords);
    return float4(colour.rgb, 1.0);
}*/

/*
float4 PS(PS_INPUT input) : SV_Target0
{
    return float4(0.0, 1.0, 0.0, 1.0);
}*/

float4 PS(PS_INPUT input) : SV_Target0
{
    //was upside down so this flips it
    float2 flip = float2(input.TexCoords.x, 1.0 - input.TexCoords.y);
    
    float4 colour = tex.Sample(samplerLinear, flip);
    
    //brighter as too dark to see
    colour.rgb = colour.rgb * 5;
    
    return colour;
}