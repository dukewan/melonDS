#version 140

in vec2 vPosition;
uniform float uWideRatio; // the view's width against the DS's: its own 256 in the middle

smooth out vec2 fTexcoord;

void main()
{
    fTexcoord = (vec2(vPosition.x * uWideRatio, vPosition.y) + vec2(1.0)) * vec2(0.5, 0.375);
    gl_Position = vec4(vPosition, 0.0, 1.0);
}
