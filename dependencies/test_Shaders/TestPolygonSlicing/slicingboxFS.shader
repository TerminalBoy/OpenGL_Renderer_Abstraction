#version 330 core

out vec4 FragColor;

uniform bool slicing_box_preview;

void main() {
  if (!slicing_box_preview) discard;
  
  FragColor = vec4(0.2, 0.9, 0.2, 0.4);
}
