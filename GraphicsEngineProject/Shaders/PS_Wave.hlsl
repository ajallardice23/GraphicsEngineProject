//Similarly to explained in the video I linked in the vertex shader, I will use a combination of colours to visualise the waves. After finishing the wave vertex, the waves aren't visible properly due to the colour all being the same
//At this point I am going  to add a height to my vertex shader to determine amplitude

Texture2D tex : register(t0);
SamplerState samplerLinear : register(s0);

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
    float wHeight : TEXCOORD1;
};

/*float4 PS(PS_INPUT input) : SV_Target0
{
    float4 colour = tex.Sample(samplerLinear, input.TexCoords);
    return float4(colour.rgb, 1.0);
}*/


float4 PS(PS_INPUT input) : SV_Target0
{
    //Site i used for picking colour -  https://antongerdelan.net/colour/
    

    
    //{HEIGHT COULOUR MAP}

    //Dark blue (deep)
    float3 darkB = float3(0.00, 0.0600, 0.360);
    
    
    //Light blue (surface/shallow water)
    float3 lightB = float3(0.0740, 0.459, 0.740);
    
    
    //White (I will use this for the top of the wave)
    float3 white = float3(0.956, 1.00, 1.00);

    //height-colour ratio (basically the higher the wavepoint higher the colour)
    float heightP = smoothstep(-0.3, 0.3, input.wHeight);
    
    //lerp - between darkB(0) and lightb(1) what colour to pick
    float3 waveColour = lerp(darkB, lightB, heightP);
    
    //add foam to top of wave if is close to top
    float3 foamTest = lerp(0.24, 0.36, input.wHeight);
    float3 outColour = lerp(waveColour, white, foamTest);
    

    //crash effect ontop of wave
    //this is to make it look likee the wave is closing in on itself
    float crash = smoothstep(0.28, 0.33, input.wHeight);
    outColour += crash * 0.2;
    
    return float4(outColour, 1.0);
    

}

/*Old code (just colours it all blue (can barely see an ctual wave))
float4 PS(PS_INPUT input) : SV_Target0
{
    
    
    return float4(0.00, 0.0230, 0.460, 1.0f);

}*/

