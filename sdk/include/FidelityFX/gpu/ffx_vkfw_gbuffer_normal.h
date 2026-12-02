// vkfw: the engine's G-buffer normal, read by the effects' normal loads in place of their linear unpack (vkfw queue item 42).
//
// Every effect here unpacks its normal input as x * normalsUnpackMul + normalsUnpackAdd, which cannot express an octahedral
// encoding. A normalsUnpackMul of 0 -- which no linear unpack can use, since it collapses every normal to one -- names the
// engine's NormalTangent instead (shaders/Utils/GBuffer.hlsli): RGB10A2, .xy the normal folded onto the octahedron (* 0.5 + 0.5),
// .z the tangent's angle (not read here), .w two flag bits whose bit 1 says a surface was drawn. Where none was, the decode is the
// zero vector, as (0.5, 0.5, 0.5) gave with the engine's old decoded copy. Keep the decode identical to GBuffer_DecodeOctahedral.

#ifndef FFX_VKFW_GBUFFER_NORMAL_H
#define FFX_VKFW_GBUFFER_NORMAL_H

FfxFloat32x3 ffxVkfwDecodeGBufferNormal(FfxFloat32x4 encoded)
{
    if ((FfxUInt32(round(ffxSaturate(encoded.w) * 3.0f)) & 2u) == 0u)
        return FfxFloat32x3(0.0f, 0.0f, 0.0f);
    FfxFloat32x2 f = encoded.xy * 2.0f - 1.0f;
    FfxFloat32x3 n = FfxFloat32x3(f.x, f.y, 1.0f - abs(f.x) - abs(f.y));
    FfxFloat32 t = ffxSaturate(-n.z);
    n.x += n.x >= 0.0f ? -t : t;
    n.y += n.y >= 0.0f ? -t : t;
    return normalize(n);
}

// The normal a load hands on: the octahedral decode for an unpack multiplier of 0, else the effect's linear unpack, normalized.
FfxFloat32x3 ffxVkfwUnpackNormal(FfxFloat32x4 encoded, FfxFloat32 unpackMul, FfxFloat32 unpackAdd)
{
    return unpackMul == 0.0f ? ffxVkfwDecodeGBufferNormal(encoded) : normalize(encoded.xyz * unpackMul + unpackAdd);
}

// The same, the linear unpack not normalized (the loads that never normalized keep doing so).
FfxFloat32x3 ffxVkfwUnpackNormalRaw(FfxFloat32x4 encoded, FfxFloat32 unpackMul, FfxFloat32 unpackAdd)
{
    return unpackMul == 0.0f ? ffxVkfwDecodeGBufferNormal(encoded) : encoded.xyz * unpackMul + unpackAdd;
}

#endif // FFX_VKFW_GBUFFER_NORMAL_H
