#version 330

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoord;

uniform mat4 proj;
uniform mat4 model;
uniform mat4 view;

out float incidence_lum;
out vec2 vsoTexCoord;

void main() {
  const vec3 Ld = vec3(-1.0 / 1.4142, -1.0 / 1.4142, 0.0);
  vec3 n = (transpose(inverse(model)) * vec4(normal, 0.0)).xyz;
  incidence_lum = clamp(dot(n, -Ld), 0.0, 1.0);
  gl_Position = proj * view * model * vec4(pos, 1.0);
  vsoTexCoord = vec2(texCoord.x, 1.0 - texCoord.y);
}
