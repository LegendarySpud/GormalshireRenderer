// testing shader
#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTex;
layout (location = 2) in vec3 aNorm;
out vec2 tex_coord;
out vec3 normal;
out vec3 frag_pos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

void main() {
	gl_Position = proj * view * model * vec4(aPos, 1.0f);
	frag_pos = vec3(model * vec4(aPos, 1.0f));
	tex_coord = aTex;
	normal = mat3(transpose(inverse(model))) * aNorm;
}