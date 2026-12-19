#pragma once
#ifdef __METAL_VERSION__
#include <metal_stdlib>
using namespace metal;
typedef float3 F;
typedef float2 P;
typedef float4 V;
typedef float4x4 M;
#else
#include <simd/simd.h>
using namespace simd;
using F=simd_float3;
using P=simd_float2;
using V=simd_float4;
using M=simd_float4x4;
#endif
enum Surface { Clay, Wool, Velvet, Ore, Glass, Snow, Cedar, Silk, Paper, Ember, Iris, Nacre, Vermilion, Roof, Mountain, River, ScaleFish, Blossom, Cloud, Road, Curtain, Astral, Fire, Eyeshine, Fur, Enameled, Ink, SkySheet, Helix, Drum, Fin, Celluloid, Sprocket, VelvetBlack, Spool, Scarlet, DustGold, Raindrop, Votive };
struct Vertex { F p,n; V attr; };
struct Obj { M frame; V pigment,finish,custom; };
struct Flare { V loc,col,info,axis; };
struct Lamp {V where,power;};
struct View {
    M proj, sunMatrix[2];
    V eye,dir,right,up;  // eye + time, unit dir + near, shifted right + aspect, up + tan(V/2)
    V screen, lens, jitter, mood;
    V light, key, sky, bounce, rimDir, rim, envTop, envMid, envBase;
    V sun,moon, haze, mist, glow, shadow;
    V more, grade, stamp, weather, ripples;
    V world, control, meadow;
    V filmGate, theater, cinema, emulsion;
    Lamp lamps[32];
    V volumes[32];
};
