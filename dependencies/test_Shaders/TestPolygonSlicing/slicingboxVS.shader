#version 330 core 

layout (location = 0) in vec3 aPos;

uniform mat4 model; // transform the model matrix to camera position, then transform it by the camera front vector 1 unit
 // also apply the yaw and pitch values of the camera relative to world coordinates into the model matrix
uniform mat4 view;
uniform mat4 projection;

void main() { 

  gl_Position = projection * view * model * vec4(aPos, 1.0); 
  
}