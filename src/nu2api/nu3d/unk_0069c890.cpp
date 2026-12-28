// nu2api/nu3d/unk_0069c890.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0069c890_api.h"

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "shader_uniforms.h"

// FUNCTION: LEGOBATMAN 0x0069c890
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include <string.h>

#include <stddef.h>

// The index is the uniform's semantic.
// GLOBAL: LEGOBATMAN 0x0099af10
ShaderUniformRecord ShaderUniformRecords[118] = {
    {"ambientColor", "ambientColor", 1, 1, 7, -1, 0},                 // 0
    {"vs_sceneAmbientColor", "sceneAmbientColor", 1, 1, 3, 28, 2},    // 1
    {"incandescentGlow", "incandescentGlow", 1, 1, 7, -1, 0},         // 2
    {"vs_lightColor0", "lightColor0", 1, 1, 3, 29, 2},                // 3
    {"vs_lightColor1", "lightColor1", 1, 1, 3, 30, 2},                // 4
    {"vs_lightColor2", "lightColor2", 1, 1, 3, 31, 2},                // 5
    {"vs_lightPosition0", "lightPosition0", 1, 1, 3, 32, 2},          // 6
    {"vs_lightPosition1", "lightPosition1", 1, 1, 3, 33, 2},          // 7
    {"vs_lightPosition2", "lightPosition2", 1, 1, 3, 34, 2},          // 8
    {"bitangentFlip", NULL, 1, 1, 1, -1, 0},                          // 9
    {NULL, "surface_params", 1, 1, 6, -1, 0},                         // 10
    {NULL, "surface_params2", 1, 1, 6, -1, 0},                        // 11
    {NULL, "specular_params", 1, 1, 2, -1, 0},                        // 12
    {NULL, "envmap_params", 1, 1, 6, -1, 0},                          // 13
    {"vtf_kHeight", NULL, 1, 1, 5, -1, 0},                            // 14
    {NULL, "vtf_kNormal", 1, 1, 6, -1, 0},                            // 15
    {NULL, "gooch_params", 1, 1, 2, -1, 0},                           // 16
    {"world", NULL, 4, 4, 1, 16, 0},                                  // 17
    {"vs_view", NULL, 4, 4, 1, 12, 1},                                // 18
    {"viewProj", NULL, 4, 4, 1, 0, 2},                                // 19
    {"worldViewProj", NULL, 4, 4, 1, 20, 0},                          // 20
    {"worldView", NULL, 4, 4, 1, 24, 0},                              // 21
    {"motion", NULL, 4, 4, 1, 41, 0},                                 // 22
    {"waterTable", NULL, 32, 1, 1, -1, 0},                            // 23
    {"skinMatrix", NULL, 32, 4, 1, -1, 0},                            // 24
    {"blendShapesCount", NULL, 1, 1, 1, 55, 0},                       // 25
    {"blendShapes", NULL, 16, 1, 1, -1, 0},                           // 26
    {"blendShapes[0]", NULL, 1, 1, 1, 56, 0},                         // 27
    {"blendShapes[1]", NULL, 1, 1, 1, 57, 0},                         // 28
    {"blendShapes[2]", NULL, 1, 1, 1, 58, 0},                         // 29
    {"blendShapes[3]", NULL, 1, 1, 1, 69, 0},                         // 30
    {"blendShapes[4]", NULL, 1, 1, 1, 60, 0},                         // 31
    {"blendShapes[5]", NULL, 1, 1, 1, 61, 0},                         // 32
    {"blendShapes[6]", NULL, 1, 1, 1, 62, 0},                         // 33
    {"blendShapes[7]", NULL, 1, 1, 1, 63, 0},                         // 34
    {NULL, "fs_lightParams", 6, 1, 2, 29, 1},                         // 35
    {NULL, "layer0_sampler", 0, 0, 2, -1, 0},                         // 36
    {NULL, "layer1_sampler", 0, 0, 2, -1, 0},                         // 37
    {NULL, "layer2_sampler", 0, 0, 2, -1, 0},                         // 38
    {NULL, "layer3_sampler", 0, 0, 2, -1, 0},                         // 39
    {NULL, "specular_sampler", 0, 0, 2, -1, 0},                       // 40
    {NULL, "specular2_sampler", 0, 0, 2, -1, 0},                      // 41
    {NULL, "surface_sampler", 0, 0, 2, -1, 0},                        // 42
    {NULL, "surface2_sampler", 0, 0, 2, -1, 0},                       // 43
    {NULL, "detailSurface_sampler", 0, 0, 2, -1, 0},                  // 44
    {"vertexFetch_sampler", NULL, 0, 0, 1, -1, 0},                    // 45
    {NULL, "envmap_samplerCube", 0, 0, 2, -1, 0},                     // 46
    {NULL, "envmap_samplerSphere", 0, 0, 2, -1, 0},                   // 47
    {NULL, "ps2_shinemap_sampler", 0, 0, 2, -1, 0},                   // 48
    {NULL, "vtfNormal_sampler", 0, 0, 2, -1, 0},                      // 49
    {NULL, "fragmentUniforms_sampler", 0, 0, 2, -1, 0},               // 50
    {"layer0_diffuse", "layer0_diffuse", 1, 1, 6, -1, 0},             // 51
    {NULL, "layer1_diffuse", 1, 1, 6, -1, 0},                         // 52
    {NULL, "layer2_diffuse", 1, 1, 6, -1, 0},                         // 53
    {NULL, "layer3_diffuse", 1, 1, 6, -1, 0},                         // 54
    {"kTint", NULL, 1, 1, 1, 40, 2},                                  // 55
    {NULL, "specular_specular", 1, 1, 6, -1, 0},                      // 56
    {NULL, "specular2_specular", 1, 1, 6, -1, 0},                     // 57
    {NULL, "refraction_color", 1, 1, 6, -1, 0},                       // 58
    {NULL, "refraction_kIndex", 1, 1, 6, -1, 0},                      // 59
    {NULL, "backBuffer_sampler", 0, 0, 2, -1, 0},                     // 60
    {"vs_screenSize", "fs_screenSize", 1, 1, 3, 45, 1},               // 61
    {NULL, "time", 1, 1, 2, 46, 1},                                   // 62
    {"uvOffset0", NULL, 1, 1, 1, -1, 0},                              // 63
    {"uvOffset1", NULL, 1, 1, 1, -1, 0},                              // 64
    {"uvOffset2", NULL, 1, 1, 1, -1, 0},                              // 65
    {"uvOffset3", NULL, 1, 1, 1, -1, 0},                              // 66
    {NULL, "fog_color", 1, 1, 2, 47, 1},                              // 67
    {"fog_params", NULL, 1, 1, 1, 48, 1},                             // 68
    {"vs_projection_params", "fs_projection_params", 1, 1, 3, 49, 1}, // 69
    {"vs_frustum_params", "fs_frustum_params", 1, 1, 3, 50, 1},       // 70
    {NULL, "lego_params", 1, 1, 2, -1, 0},                            // 71
    {"ps2ShineMtx", NULL, 4, 4, 1, 35, 1},                            // 72
    {"vs_lightingAdjust", "fs_lightingAdjust", 1, 1, 3, 64, 2},       // 73
    {NULL, "averageLightColor", 1, 1, 2, 0, 2},                       // 74
    {NULL, "averageLightDir", 1, 1, 2, 1, 2},                         // 75
    {"lightRotationMtx", NULL, 4, 4, 1, 67, 1},                       // 76
    {"offsetTable", NULL, 8, 1, 1, 71, 0},                            // 77
    {"vertexGroupStates", NULL, 32, 1, 1, 79, 0},                     // 78
    {"fxAttributes", NULL, 1, 1, 1, -1, 0},                           // 79
    {"dappleLimit", NULL, 1, 1, 1, -1, 0},                            // 80
    {NULL, "diffenvmap_samplerCube", 0, 0, 2, -1, 0},                 // 81
    {NULL, "carpaint_params", 1, 1, 2, -1, 0},                        // 82
    {NULL, "carpaint_tints", 4, 1, 2, -1, 0},                         // 83
    {"worldParams", NULL, 12, 4, 1, 16, 0},                           // 84
    {"wind_sampler", NULL, 0, 0, 1, -1, 0},                           // 85
    {"wind_params", NULL, 1, 1, 1, -1, 0},                            // 86
    {"worldViewInverseTranspose", NULL, 4, 4, 1, 24, 1},              // 87
    {"vs_viewInverseTranspose", NULL, 4, 4, 1, 12, 1},                // 88
    {"worldCamPos", NULL, 1, 1, 1, 39, 0},                            // 89
    {NULL, "diffenv_params", 1, 1, 2, -1, 0},                         // 90
    {NULL, "fractal_params", 1, 1, 2, -1, 0},                         // 91
    {NULL, "perm_sampler", 0, 0, 2, -1, 0},                           // 92
    {NULL, "permgrad_sampler", 0, 0, 2, -1, 0},                       // 93
    {NULL, "specularDirection", 1, 1, 2, 51, 2},                      // 94
    {"lightmapOffset", NULL, 1, 1, 1, 52, 2},                         // 95
    {NULL, "texAnimMap_sampler", 0, 0, 2, -1, 0},                     // 96
    {NULL, "texAnimCurves_sampler", 0, 0, 2, -1, 0},                  // 97
    {"shadowCastingObject", NULL, 1, 1, 1, 111, 0},                   // 98
    {NULL, "dynamicPointLight_Color", 4, 1, 2, 65, 0},                // 99
    {NULL, "dynamicPointLight_Position", 4, 1, 2, 69, 0},             // 100
    {NULL, "dynamicPointLightData", 9, 1, 2, 65, 0},                  // 101
    {NULL, "spotLightColor", 1, 1, 2, 74, 0},                         // 102
    {NULL, "spotLightPosRadius", 1, 1, 2, 75, 0},                     // 103
    {NULL, "spotLightFactors", 1, 1, 2, 76, 0},                       // 104
    {NULL, "spotLightData", 7, 1, 2, 74, 0},                          // 105
    {NULL, "envRotation", 4, 4, 2, -1, 0},                            // 106
    {"vs_fastBlendWeights", NULL, 1, 1, 1, 4, 2},                     // 107
    {"vtf_kOffset", NULL, 1, 1, 5, -1, 0},                            // 108
    {NULL, "dynamicPointLight_Ambient", 1, 1, 2, 73, 0},              // 109
    {NULL, "spotLightViewProj", 4, 4, 2, 77, 0},                      // 110
    {NULL, "specLightColor0", 1, 1, 2, 81, 2},                        // 111
    {NULL, "specLightColor1", 1, 1, 2, 82, 2},                        // 112
    {NULL, "specLightColor2", 1, 1, 2, 83, 2},                        // 113
    {NULL, "specLightPosition0", 1, 1, 2, 84, 2},                     // 114
    {NULL, "specLightPosition1", 1, 1, 2, 85, 2},                     // 115
    {NULL, "specLightPosition2", 1, 1, 2, 86, 2},                     // 116
    {NULL, "specLightData", 6, 1, 2, 81, 2},                          // 117
};

// TCS layout, from saga-pc nu2api/nu3d/nushader.h

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
// FUNCTION: LEGOBATMAN 0x0069c8b0
extern "C" ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
  i32 i;
  for (i = 0; i < 118; ++i) {
    if ((ShaderUniformRecords[i].fragment_name != NULL &&
         strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
        (ShaderUniformRecords[i].vertex_name != NULL &&
         strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
      return &ShaderUniformRecords[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0069ca30
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0069cad0
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c890(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
