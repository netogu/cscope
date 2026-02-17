#version 330 core

// Location 0 matches the Position attribute
// Location 1 matches the TexCoord attribute
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

void main() {
    // We pass the 2D position into the 4D gl_Position
    gl_Position = vec4(aPos, 0.0, 1.0);
    
    // Pass the UV coordinates to the fragment shader
    TexCoord = aTexCoord;
}
