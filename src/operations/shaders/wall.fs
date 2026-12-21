#version 330

uniform sampler2D texture0;
uniform bool effectsEnabled;
uniform float distortion;
uniform float waves;
uniform float solarisation;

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
    if (tone >= 0.50) return vec3(0.40, 0.93, 1.00);
    if (tone >= 0.36) return vec3(1.00, 0.32, 0.48);
    if (tone >= 0.28) return vec3(0.72, 0.035, 0.30);
    return vec3(0.10, 0.025, 0.17);
}

vec3 wallInk(vec3 stone, vec3 tint, float amount)
{
    float tone = luminance(tint) + 4.0 * (luminance(stone) - 0.72);
    return posterise(solarise(tone, amount));
}

vec3 applyShadow(vec3 surface, float elevation, float shadowTop)
{
    float shade = 0.6 - smoothstep(shadowTop - 0.18, shadowTop, elevation);
    vec3 light = mix(vec3(1.0), vec3(0.42, 0.46, 0.62), shade);
    return surface * light;
}

void main()
{
    vec2 uv = effectsEnabled ? distort(fragTexCoord, distortion, waves) : fragTexCoord;
    vec3 stone = texture(texture0, uv).rgb;
    vec3 surface = effectsEnabled ? wallInk(stone, fragColor.rgb, solarisation) : stone;

    // WallSource anchors v = 0 two tiles above the base. Shadows use undistorted tile coordinates.
    float elevation = 2.0 - fragTexCoord.y;
    float shadowTop = fragColor.a * 36.0; // 9 standard walls, each 4 tiles high
    finalColor = vec4(applyShadow(surface, elevation, shadowTop), 1.0);
}
