#ifndef FOG_H
#define FOG_H

float nlRenderFogFade(float relativeDist, vec3 FOG_COLOR, vec2 FOG_CONTROL) {
  #ifdef NL_FOG
    float fade = smoothstep(FOG_CONTROL.x, FOG_CONTROL.y, relativeDist);

    // misty effect
    float density = NL_MIST_DENSITY*(19.0 - 18.0*FOG_COLOR.g);
    #ifdef NL_UNDERWATER_FOG
      // thinner fog underwater only
      if (detectUnderwater(FOG_COLOR, FOG_CONTROL)) {
        fade *= NL_UNDERWATER_FOG;
        density *= NL_UNDERWATER_FOG;
      }
    #endif
    fade += (1.0-fade)*(0.3-0.3*exp(-relativeDist*relativeDist*density));

    return NL_FOG * fade;
  #else
    return 0.0;
  #endif
}

// Shafts of light that fan out from the real sun (sunDir), shown as stronger fog on terrain. Only at dawn and dusk.
float nlRenderGodRayIntensity(vec3 worldPos, float t, vec2 uv1, float relativeDist, vec3 FOG_COLOR, float rainFactor, vec3 sunDir) {
  vec3 n = normalize(worldPos);
  float mask = smoothstep(0.30, 0.95, dot(n, sunDir)); // only towards the sun

  // angle around the sun axis: one streak pattern that converges on the sun
  vec3 r = normalize(cross(vec3(0.0, 1.0, 0.0), sunDir));
  vec3 u = cross(sunDir, r);
  float a = atan2(dot(n, u), dot(n, r));

  float vol = sin(9.0*a + 0.12*t)*sin(4.0*a - 0.08*t + 1.7);
  vol *= vol*mask*uv1.y; // uv1.y: no shafts in caves and under roofs
  vol *= relativeDist;

  // dawn/dusk mask
  vol *= clamp(3.0*(FOG_COLOR.r-FOG_COLOR.b), 0.0, 1.0);

  // no dawn light at all in rainy skies (fully gone well before full rain)
  vol *= 1.0 - smoothstep(0.0, 0.3, rainFactor);

  vol = smoothstep(0.0, 0.10, vol); // soft shaft edges
  return 0.7*vol; // shafts never fully replace the surface with the sky color
}

#endif
