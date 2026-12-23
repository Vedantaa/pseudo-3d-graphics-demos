// The same signals as in signals.h. GLSL receives time and distance as floats.
uniform vec4 artworkMotion;   // time, distance, speed, heading
uniform vec3 artworkElevation; // height, vertical speed, pulse
uniform int artworkSeed;

struct Signals {
    float time;
    float distance;
    float speed;
    float heading;
    float height;
    float vertical_speed;
    float pulse;
    uint seed;
};

Signals readSignals()
{
    return Signals(artworkMotion.x, artworkMotion.y, artworkMotion.z, artworkMotion.w,
                   artworkElevation.x, artworkElevation.y, artworkElevation.z, uint(artworkSeed));
}
