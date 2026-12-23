#version 330

// Camera origin in tiles and unit forward direction.
uniform vec4 camera;
uniform vec3 ground; // scale, contrast, accumulated drift
in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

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
    vec2 warp = vec2(noise(p + warpDrift * t),
                     noise(p.yx + crossWarpDrift * t + crossWarpOffset));
    vec2 q = p + warpStrength * (warp - 0.5);
    float field = layerWeights.x * noise(q + baseDrift * t)
                + layerWeights.y * noise(detailScales.x * q + detailDrifts.x * t)
                + layerWeights.z * noise(detailScales.y * q + detailDrifts.y * t);
    float veins = 1.0 - smoothstep(veinEdges.x, veinEdges.y, abs(field - veinCenter));
    return stoneBaseTone + stoneFieldWeight * field + stoneVeinWeight * veins;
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
    float detail = 1.0 - smoothstep(detailFade.x, detailFade.y, length(fwidth(p)));
    float tone = distantTone + (stone(p, ground.z) - distantTone) * ground.y * detail;
    finalColor = vec4(mix(slate, chalk, clamp(tone, 0.0, 1.0)) * fragColor.rgb, 1.0);
}
