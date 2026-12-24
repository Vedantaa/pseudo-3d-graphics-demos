#version 330

// Camera origin in tiles and unit forward direction.
uniform vec4 camera;
uniform vec3 ground; // scale, contrast, accumulated drift
uniform sampler2D texture0; // Baked floor shadow coverage
uniform vec2 shadowMapSize; // Map dimensions in tiles
in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

void main()
{
    // Solid risers and animated water already carry their final colour.
    if (fragTexCoord.y <= 0.0) {
        finalColor = fragColor;
        return;
    }
    vec2 forward = camera.zw;
    vec2 ray = forward + vec2(-forward.y, forward.x) * fragTexCoord.x;
    vec2 world = camera.xy + ray / fragTexCoord.y;
    vec2 p = world * ground.x;

    vec2 footprint = fwidth(p);
    float span = max(footprint.x, footprint.y);
    vec3 color = groundArtwork(p, ground.z, span, ground.y, readSignals());
    float shadow = texture(texture0, world / shadowMapSize).r;
    finalColor = vec4(groundShadow(clamp(color, 0.0, 1.0) * fragColor.rgb, shadow), 1.0);
}
