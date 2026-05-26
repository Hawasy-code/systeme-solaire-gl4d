#version 330

uniform vec4 couleur;
uniform sampler2D tex;
uniform int text;

in vec2 vsoTexCoord;
in float incidence_lum;
out vec4 fragColor;


void main() {
  if(text != 0) {
    float lumiere = 0.3 + 0.7 * incidence_lum;  /* minimum 0.3 = jamais noir */
    fragColor = vec4(lumiere * texture(tex, vsoTexCoord).rgb, 1.0);
  } else {
      float lumiere = 0.3 + 0.7 * incidence_lum;
      fragColor = vec4(lumiere * couleur.rgb, couleur.a);
  }
}
