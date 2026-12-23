#version 330

uniform sampler2D texture0;
uniform bool effectsEnabled;
uniform float distortion;
uniform float waves;
uniform float solarisation;
uniform vec2 wallGeometry; // eye height and maximum wall height, in tiles

in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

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

vec3 applyShadow(vec3 surface, float elevation, float shadowTop)
{
    float shade = shadowStrength - smoothstep(shadowTop - shadowEdgeWidth, shadowTop, elevation);
    vec3 light = mix(vec3(1.0), shadowTint, shade);
    return surface * light;
}

void main()
{
    vec2 uv = effectsEnabled ? distort(fragTexCoord, distortion, waves) : fragTexCoord;
    vec3 stone = texture(texture0, uv).rgb;
    vec3 surface = effectsEnabled ? wallInk(stone, fragColor.rgb, solarisation) : stone;

    // WallSource anchors v = 0 at the resting eye height. Shadows use undistorted tile coordinates.
    float elevation = wallGeometry.x - fragTexCoord.y;
    float shadowTop = fragColor.a * wallGeometry.y;
    finalColor = vec4(applyShadow(surface, elevation, shadowTop), 1.0);
}
