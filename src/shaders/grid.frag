#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform vec2 u_resolution;

void main() {
    // 1. Center UVs to (-0.5, 0.5)
    vec2 uv = TexCoord - 0.5;

    // 2. Define our target grid size
    float targetX = 10.0;
    float targetY = 8.0;

    // 3. Map UVs to the Grid Space
    // This forces the screen to be exactly 10 units wide and 8 units high
    vec2 gridUV = uv * vec2(targetX, targetY);

    // 4. Major Grid Lines
    // The +0.5/-0.5 offset ensures the center (0,0) is always a line
    vec2 grid = abs(fract(gridUV + 0.5) - 0.5) / fwidth(gridUV);
    float line = min(grid.x, grid.y);
    float gridMask = 1.0 - smoothstep(0.0, 1.2, line);

    // 5. Center Axes
    // We use fwidth on the raw UVs for perfectly sharp center lines
    vec2 axes = abs(uv) / fwidth(uv);
    float axesMask = 1.0 - smoothstep(0.0, 2.0, min(axes.x, axes.y));

    // 6. Minor Ticks (4 ticks = 5 segments)
    float segmentsPerDiv = 4.0; 
    vec2 tickPattern = abs(fract(gridUV * segmentsPerDiv + 0.5) - 0.5) / fwidth(gridUV * segmentsPerDiv);
    
    // Physical length of the ticks (scaled for the 10x8 space)
    float tickLen = 0.05; 
    
    // Vertical dashes on the horizontal axis
    float xTicks = step(abs(gridUV.y), tickLen) * (1.0 - smoothstep(0.0, 1.2, tickPattern.x));
    // Horizontal dashes on the vertical axis
    float yTicks = step(abs(gridUV.x), tickLen) * (1.0 - smoothstep(0.0, 1.2, tickPattern.y));

    // 7. Coloring
    vec3 backColor = vec3(0.0, 0.02, 0.0);
    vec3 dimGrid  = vec3(0.0, 0.2, 0.0);
    vec3 brightGreen = vec3(0.0, 0.5, 0.0);

    vec3 color = mix(backColor, dimGrid, gridMask);
    float highlights = max(axesMask, max(xTicks, yTicks));
    color = mix(color, brightGreen, highlights);

    FragColor = vec4(color, 1.0);
}
