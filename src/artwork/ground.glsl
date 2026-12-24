// Muted stone palette and texture controls. Higher densities give smaller features.
const vec3 baseTone = vec3(0.315, 0.302, 0.284);
const float grainDensity = 2.0;
const float grainStrength = 0.22;
const float blotchDensity = 1.4;
const float blotchStrength = 1.14;

const float groundShadowStrength = 0.65;
const vec3 groundShadowTint = vec3(0.42, 0.46, 0.62);

vec3 groundShadow(vec3 color, float coverage)
{
    return color * mix(vec3(1.0), groundShadowTint, coverage * groundShadowStrength);
}

float hash(vec2 cell)
{
    vec3 p = fract(cell.xyx * vec3(0.1031, 0.1030, 0.0973));
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

// Interpolate neighbouring random values to soften patch edges.
float noiseField(vec2 p)
{
    vec2 cell = floor(p);
    vec2 t = smoothstep(vec2(0.0), vec2(1.0), fract(p));
    float a = mix(hash(cell), hash(cell + vec2(1, 0)), t.x);
    float b = mix(hash(cell + vec2(0, 1)), hash(cell + vec2(1, 1)), t.x);
    return mix(a, b, t.y) * 2.0 - 1.0;
}

// Fade each grain size before it becomes smaller than a pixel.
float gravel(vec2 p, float footprint)
{
    float visible = 1.0 - smoothstep(0.35, 1.0, footprint);
    return visible * (2.0 * smoothstep(-0.65, 0.65, noiseField(p)) - 1.0);
}

vec3 groundArtwork(vec2 point, float drift, float footprint, float contrast, Signals signals)
{
    vec2 fine = point * grainDensity;
    float span = footprint * grainDensity;
    float grains = 0.65 * gravel(fine, span)
                 + 0.35 * gravel(mat2(0.4, 0.3, -0.3, 0.4) * fine, span * 0.5);

    // Crossfade random fields in place so the stones never slide.
    vec2 patchPoint = point * blotchDensity;
    patchPoint += 0.24 * noiseField(patchPoint * 3.0);
    vec2 seed = vec2(37, 71);
    vec2 current = patchPoint + seed * floor(drift);
    float patches = mix(noiseField(current), noiseField(current + seed),
                        smoothstep(0.0, 1.0, fract(drift)));
    patches *= 1.0 - smoothstep(0.35, 1.0, footprint * blotchDensity);
    return baseTone + contrast * (grainStrength * grains + blotchStrength * patches);
}
