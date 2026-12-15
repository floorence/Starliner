#version 330 core
out vec4 FragColor;

in vec3 texCoord;

uniform samplerCube skybox;

void main() {
    FragColor = texture(skybox, texCoord) * 10; // times 10 to be bright enough to show up under hdr
}