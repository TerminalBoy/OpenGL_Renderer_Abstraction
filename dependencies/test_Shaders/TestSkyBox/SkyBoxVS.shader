#version 330 core

layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 projection;
uniform mat4 view;

void main(){
  
  TexCoords = aPos;
  vec4 pos = projection * mat4(mat3(view)) * vec4(aPos, 1.0); // discard translation
  gl_Position = pos.xyww; // to keep the z value after perspective division equal to 1. so depth = 1, situable for early depth testing
}