// testing shader
#version 460 core
in vec2 tex_coord;
in vec3 normal;
in vec3 frag_pos;
out vec4 frag_colour;
uniform sampler2D tex;
// uniform sampler2D tex2;
uniform vec3 light_colour;
uniform vec3 light_pos;
uniform vec3 ambient;
uniform vec3 view_pos;
uniform int shine;
uniform float finish;
uniform float spec_strength;

void main() {
	vec3 obj_colour = vec3(texture(tex, tex_coord));
	vec3 light_dir = normalize(light_pos - frag_pos);
	vec3 view_dir = normalize(view_pos - frag_pos);
	float brightness = 1.0f/dot(light_pos - frag_pos, light_pos - frag_pos);
	
	vec3 reflect_dir = reflect(-light_dir, normal);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0f), shine);
	vec3 specular = spec_strength * spec * light_colour * brightness;
	vec3 norm = normalize(normal);
	float diff = max(dot(norm, light_dir), 0.0);
	vec3 diffuse = diff * light_colour * brightness;
	frag_colour = vec4(obj_colour*(ambient+diffuse+specular*(1.0f-finish))+specular*finish*light_colour, 1.0f);
	// frag_colour = texture(tex1, tex_coord);
}