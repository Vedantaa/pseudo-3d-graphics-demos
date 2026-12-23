#version 330

// Camera origin in tiles and unit forward direction.
uniform vec4 camera;
uniform vec3 ground; // scale, contrast, accumulated drift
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
    vec2 p = (camera.xy + ray / fragTexCoord.y) * ground.x;

    vec2 footprint = fwidth(p);
    float span = max(footprint.x, footprint.y);
    vec3 color = groundArtwork(p, ground.z, span, ground.y, readSignals());
    finalColor = vec4(clamp(color, 0.0, 1.0) * fragColor.rgb, 1.0);
}
