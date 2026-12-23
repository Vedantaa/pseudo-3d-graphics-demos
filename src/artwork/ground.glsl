// Dark panel colours. Every panel is sampled in world space.
const vec3 jointColor = vec3(0.030, 0.034, 0.050);
const vec3 panelDark = vec3(0.074, 0.083, 0.113);
const vec3 panelLight = vec3(0.161, 0.176, 0.215);
const vec3 insetColor = vec3(0.218, 0.244, 0.300);
const vec3 pulseColor = vec3(0.265, 0.376, 0.397);
const vec3 distantColor = vec3(0.073, 0.082, 0.112);

// Sizes are fractions of a panel, measured from its centre or edge.
const float jointWidth = 0.038;
const float frameRadius = 0.32;
const float frameWidth = 0.045;
const float blockRadius = 0.21;
const vec2 motifThresholds = vec2(0.40, 0.78);
const float insetStrength = 0.36;

// Panels stay fixed while brightness passes through their insets.
const vec2 pulseDirection = vec2(0.41, 0.28);
const float pulseRate = 2.8;
const float pulseJitter = 1.65;
const vec2 pulseRange = vec2(0.48, 0.99);
const float pulseStrength = 0.54;

// Fade fine features once their width approaches the pixel footprint.
const vec2 detailFade = vec2(0.09, 0.56);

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

// point is in world tiles multiplied by the configured pattern scale.
vec3 groundArtwork(vec2 point, float drift, float footprint, float contrast, Signals signals)
{
    float detail = 1.0 - smoothstep(detailFade.x, detailFade.y, footprint);
    vec3 panel = panelPattern(point, drift, footprint);
    return distantColor + (panel - distantColor) * (contrast * detail);
}
