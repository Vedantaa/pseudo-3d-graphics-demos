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
