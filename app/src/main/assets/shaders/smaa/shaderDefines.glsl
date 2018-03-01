#define SMAA_GLSL_3
#define SMAA_PRESET_HIGH
#define SMAA_RT_METRICS screenMetrics
#define SMAA_FLIP_Y 1

vec2 flipTexCoord(in vec2 tc) {
    return tc * vec2(1.0, -1.0) + vec2(0.0, 1.0);
}