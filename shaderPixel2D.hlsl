Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

struct PSInput
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD;
};

float4 main(PSInput input) : SV_TARGET
{
    float4 color = texture0.Sample(sampler0, input.texcoord);
    
    
    if (color.a < 0.5f) 
        discard;
    
    return color;
}



//Texture2D tex : register(t0);
//SamplerState samplerState : register(s0);

//float4 main(in float4 position : SVPosition,
//            in float2 texcoord : TEXCOORD0) : SV_TARGET
//{
//    return tex.Sample(samplerState, texcoord);
//    //return float4(1.0f, 1.0f, 1.0f, 1.0f);
//}