Texture2D tex : register(t0);
SamplerState sam : register(s0);

struct PSInput
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 main(PSInput input) : SV_TARGET
{
    float2 tiledUV = float2(frac(input.uv.x), frac(input.uv.y) * 0.25f);
    
    return tex.Sample(sam, tiledUV);
}