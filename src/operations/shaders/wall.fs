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

void main()
{
    vec3 surface = effectsEnabled
        ? wallArtwork(texture0, fragTexCoord, fragColor.rgb, distortion, waves, solarisation,
                      readSignals())
        : texture(texture0, fragTexCoord).rgb;

    // WallSource anchors v = 0 at the resting eye height. Shadows use undistorted tile coordinates.
    float elevation = wallGeometry.x - fragTexCoord.y;
    float shadowTop = fragColor.a * wallGeometry.y;
    finalColor = vec4(applyShadow(surface, elevation, shadowTop), 1.0);
}
