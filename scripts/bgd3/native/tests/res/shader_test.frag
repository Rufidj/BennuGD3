#version 130

// Fragment shader de prueba (s30_shaders): usa uno de cada tipo de uniform para que no los elimine el compilador.
varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform sampler2D mask;
uniform float u_f;
uniform int u_i;
uniform vec2 u_v2;
uniform vec3 u_v3[2];
uniform vec4 u_v4;
uniform mat4 u_m;

void main()
{
    vec4 c = texture2D(texture0, fragTexCoord);
    vec4 k = texture2D(mask, fragTexCoord);
    vec4 t = u_m * vec4(u_v3[0] + u_v3[1], float(u_i)) * u_f;
    gl_FragColor = c * 0.5 + k * 0.25 + vec4(u_v2, 0.0, 0.0) * 0.01 + u_v4 * 0.01 + t * 0.001;
}
