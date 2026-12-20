#version 330

uniform sampler2D texture0;
uniform bool posterise;
in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

vec3 wallInk()
{
    const float distortion = 0.025;  // Fraction of a texture repeat
    const float waves = 1.0;         // Whole cycles join across tile edges
    const float solarisation = 3.0;  // Radians per unit of tone

    vec2 uv = fragTexCoord;
    float frequency = 6.2831853 * waves;
    uv.x += distortion * sin(uv.y * frequency);
    uv.y += distortion * cos(uv.x * frequency);

    vec3 stone = texture(texture0, uv).rgb;
    vec3 weights = vec3(0.2126, 0.7152, 0.0722);
    float tone = dot(fragColor.rgb, weights) + 4.0 * (dot(stone, weights) - 0.72);

    // Fold brightness into alternating light and dark bands before posterising.
    tone = 0.5 + 0.5 * sin(tone * solarisation);

    vec3 ink = vec3(0.10, 0.025, 0.17);
    if (tone >= 0.28) ink = vec3(0.72, 0.035, 0.30);
    if (tone >= 0.36) ink = vec3(1.00, 0.32, 0.48);
    if (tone >= 0.50) ink = vec3(0.40, 0.93, 1.00);

    return ink;
}

void main()
{
    vec3 surface = posterise ? wallInk() : texture(texture0, fragTexCoord).rgb;

    // WallSource puts v = 0 at eye level, two tile widths above ground.
    // Use undistorted coordinates so the projected shadow follows the wall.
    float elevation = 2.0 - fragTexCoord.y;
    float shadowTop = fragColor.a * 36.0; // 9 standard walls, each 4 tiles high
    float shade = 0.6 - smoothstep(shadowTop - 0.18, shadowTop, elevation);
    vec3 light = mix(vec3(1.0), vec3(0.42, 0.46, 0.62), shade);
    finalColor = vec4(surface * light, 1.0);
}
