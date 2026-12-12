#version 460
#define __FRAG__

#extension GL_GOOGLE_include_directive: require
#include "common.glsl"

layout (location = 0u) in PSIn
{
    float2 position;
    float2 texCoord;
} m_In;

layout (location = 0u) out float4 o_Colour;

layout (push_constant) uniform PushData
{
    float2 screenResolution;
    uint32 textureHeapId;
    uint32 samplerHeapId;
} pcs;

void main()
{
//    float4 tex_colour = SAMPLE_TEXTURE(pcs.textureHeapId, pcs.samplerHeapId, m_In.texCoord);

    float4 final_colour = float4(m_In.texCoord, 0.0f, 1.0f);
    o_Colour = final_colour;
}