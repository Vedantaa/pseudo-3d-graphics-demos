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

// Distance in the maximum norm gives straight edges and square corners.
float squareCoverage(float distance, float radius, float soften)
{
    return 1.0 - smoothstep(radius - soften, radius + soften, distance);
}

vec3 panelPattern(vec2 point, float drift, float footprint)
{
    vec2 cell = floor(point);
    vec2 offset = abs(fract(point) - 0.5);
    float distance = max(offset.x, offset.y);
    float edge = max(0.0001, footprint * 0.5);
    float variation = hash(cell);
    vec3 face = mix(panelDark, panelLight, variation);

    float motif = hash(cell.yx + vec2(17, 43));
    float border = squareCoverage(distance, frameRadius, edge)
                 - squareCoverage(distance, frameRadius - frameWidth, edge);
    float block = squareCoverage(distance, blockRadius, edge);
    float inset = motif > motifThresholds.y ? block
                : motif > motifThresholds.x ? border : 0.0;

    float phase = drift * pulseRate + dot(cell, pulseDirection) + variation * pulseJitter;
    float pulse = smoothstep(pulseRange.x, pulseRange.y, cos(phase)) * pulseStrength;
    face = mix(face, mix(insetColor, pulseColor, pulse), inset * (insetStrength + pulse));

    // Blend across the shared joint before the two independent panels meet.
    float panel = squareCoverage(distance, 0.5 - jointWidth, edge);
    return mix(jointColor, face, panel);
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

    vec2 footprint = fwidth(p);
    float span = max(footprint.x, footprint.y);
    float detail = 1.0 - smoothstep(detailFade.x, detailFade.y, span);
    vec3 panel = panelPattern(p, ground.z, span);
    vec3 color = distantColor + (panel - distantColor) * (ground.y * detail);
    finalColor = vec4(clamp(color, 0.0, 1.0) * fragColor.rgb, 1.0);
}
