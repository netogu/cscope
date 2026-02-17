#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform float u_waveData[1000]; // Match your MAX_SAMPLES
uniform int u_sampleCount;

void main() {
    // 1. Map X to array index
    float xMap = TexCoord.x * float(u_sampleCount - 1);
    int idx = int(xMap);
    float weight = fract(xMap);

    // 2. Smoothly interpolate between samples
    float y1 = u_waveData[idx];
    float y2 = u_waveData[min(idx + 1, u_sampleCount - 1)];
    float signalY = mix(y1, y2, weight);

    // 3. Convert pixel Y to grid space (-4 to 4)
    float pixelY = (TexCoord.y - 0.5) * 8.0;

    // 4. Calculate Distance
    float dist = abs(pixelY - signalY);

    // 5. Glow Math
    // Lower numbers = Thicker line/glow
    float core = exp(-dist * dist * 200.0);   // Bright center
    float glow = exp(-dist * dist * 10.0) * 0.4; // Soft outer glow

    vec3 phosphorColor = vec3(0.1, 1.0, 0.4);
    float intensity = core + glow;

    // Only output color if there's intensity to save performance
    if (intensity < 0.01) discard;

    FragColor = vec4(phosphorColor * intensity, intensity);
}
