#version 320 es

in vec2 vPosition;
out vec2 fTexcoord;
in vec2 vTexcoord;

uniform float uWideRatio; // a wider 3D view's width against the DS's 256

void main()
{
    gl_Position = vec4(vPosition, 0.0, 1.0);
    // the DS's 0..256 in the middle of the output, what is outside it beside it
    fTexcoord = vec2((vTexcoord.x - 128.0) * uWideRatio + 128.0, vTexcoord.y);
}

