const vec3 posterThresholds = vec3(0.50, 0.36, 0.28);
const vec3 highlightInk = vec3(0.40, 0.93, 1.00);
const vec3 lightInk = vec3(1.00, 0.32, 0.48);
const vec3 midInk = vec3(0.72, 0.035, 0.30);
const vec3 darkInk = vec3(0.10, 0.025, 0.17);
const float stoneContrast = 4.0;
const float stoneReference = 0.72;
const float shadowStrength = 0.6;
const float shadowEdgeWidth = 0.18;
const vec3 shadowTint = vec3(0.42, 0.46, 0.62);

vec2 distort(vec2 uv, float strength, float cycles)
{
    float frequency = 6.2831853 * cycles;
    uv.x += strength * sin(uv.y * frequency);
    uv.y += strength * cos(uv.x * frequency);
    return uv;
}

float luminance(vec3 color)
{
    return dot(color, vec3(0.2126, 0.7152, 0.0722));
}

float solarise(float tone, float amount)
{
    return 0.5 + 0.5 * sin(tone * amount);
}

vec3 posterise(float tone)
{
    if (tone >= posterThresholds.x) return highlightInk;
    if (tone >= posterThresholds.y) return lightInk;
    if (tone >= posterThresholds.z) return midInk;
    return darkInk;
}

vec3 wallInk(vec3 stone, vec3 tint, float amount)
{
    float tone = luminance(tint) + stoneContrast * (luminance(stone) - stoneReference);
    return posterise(solarise(tone, amount));
}

// UV is in texture repeats. The photograph and depth tint are supplied by the renderer.
vec3 wallArtwork(sampler2D image, vec2 uv, vec3 tint, float strength,
                float cycles, float amount, Signals signals)
{
    vec3 stone = texture(image, distort(uv, strength, cycles)).rgb;
    return wallInk(stone, tint, amount);
}

vec3 applyShadow(vec3 surface, float elevation, float shadowTop)
{
    float shade = shadowStrength - smoothstep(shadowTop - shadowEdgeWidth, shadowTop, elevation);
    vec3 light = mix(vec3(1.0), shadowTint, shade);
    return surface * light;
}
