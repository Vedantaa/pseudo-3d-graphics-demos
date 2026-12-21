#version 330

// Camera origin in tiles and unit forward direction.
uniform vec4 camera;
uniform vec3 ground; // scale, contrast, accumulated drift
in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

const vec3 slate = vec3(0.255, 0.265, 0.28);
const vec3 chalk = vec3(0.945, 0.95, 0.955);

float hash(vec2 cell)
{
    vec3 p = fract(cell.xyx * vec3(0.1031, 0.1030, 0.0973));
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

float noise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + vec2(1)), f.x), f.y);
}

float stone(vec2 p, float t)
{
    // Bend two layers past each other to form pale mineral veins.
    vec2 warp = vec2(noise(p + vec2(0.23, -0.31) * t),
                     noise(p.yx + vec2(-0.19, 0.27) * t + 17.0));
    vec2 q = p + 1.65 * (warp - 0.5);
    float field = 0.66 * noise(q + vec2(-0.32, 0.12) * t)
                + 0.24 * noise(3.1 * q - 0.16 * t)
                + 0.10 * noise(9.7 * q + 0.23 * t);
    float veins = 1.0 - smoothstep(0.012, 0.08, abs(field - 0.54));
    return 0.12 + 0.5 * field + 0.5 * veins;
}

void main()
{
    // Solid risers and animated water already carry their final colour.
    if (fragTexCoord.y <= 0.0) {
        finalColor = fragColor;
        return;
    }
    vec2 forward = camera.zw;
    vec2 ray = forward + vec2(-forward.y, forward.x) * fragTexCoord.x;
    vec2 p = (camera.xy + ray / fragTexCoord.y) * ground.x;
    // Fade subpixel detail at grazing angles to prevent horizon shimmer.
    float detail = 1.0 - smoothstep(0.035, 0.45, length(fwidth(p)));
    float tone = 0.45 + (stone(p, ground.z) - 0.45) * ground.y * detail;
    finalColor = vec4(mix(slate, chalk, clamp(tone, 0.0, 1.0)) * fragColor.rgb, 1.0);
}
