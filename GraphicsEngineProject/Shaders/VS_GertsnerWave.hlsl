//Gertsner wave function (quite dpeendant on sin/cos)
//Various points moving in circular motions simultaneously with different pos to simulate a more realistic wave, whereas a sin wave the points just move up down so look unrealistic
//This is done by plotting both x and y values, rather than just moving the y value up and down


//If I stack multiple waves on top of eachother in different directions/different heights it will look even more realistic with adding more detail and diffrentiating looks

//To do: plot colour based on height sample from a sort of gradient? 3:32 https://youtu.be/V4yZigMSLiU _ COMPLETED


//A - Amplitude of the wave. Amplitude is essentially the depth
//k - dir
//freq - frequency
//t = time


//ADD PARTICLE SYSTEM ON TOP OF WAVE IF TIME
cbuffer WaveBuffer : register(b0)
{
    float4x4 W;
    float4x4 VP;
    
    float t;
    float3 cameraPos;
    
    //[] - Number of waves. Using a ferw to make it look more realistic
    float4 Waves[3];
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
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
    float wHeight: TEXCOORD1;
};

PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output;

    float3 p = input.Pos;
    
    float3 target = p;
    
    for (int i = 0; i < 3; i++)
    {
        //create variables from cbuffer
        float2 k = Waves[i].xy;
        float a = Waves[i].z;
        float freq = Waves[i].w;
        
        float wave = dot(k, input.Pos.xz) * freq + (t * freq);
        
        float wCos = cos(wave);
        float wSin = sin(wave);
        
        float wa = freq * a;
        //pos
        target.x -= k.x * (wa * wCos);
        target.z -= k.y * (wa * wCos);
        
        target.y -= wa * wSin;
    }

    output.wHeight = target.y;
    output.Pos = mul(float4(target, 1.0f), W);
    output.Pos = mul(output.Pos, VP);
    
    output.Normal = mul(input.Normal, (float3x3) W);
    output.Tangent = mul(input.Tangent, (float3x3) W);
    output.TexCoords = input.TexCoords;
    return output;
}