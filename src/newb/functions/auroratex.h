#ifndef AURORATEX_H
#define AURORATEX_H

// Texture aurora: layered curtains with thin vertical rays, built from one noise texture.
// Drawn on the sky dome (Sky material), so clouds in front of it hide it correctly.
// Texture channels: R = patches (where the aurora is), G = ray lines, B = slow swell of the bottom edge.
// buffer: src/materials/Sky/buffers/AuroraTexture.json (sampler name = s_ + buffer name)

#ifdef NL_AURORA_TEX

SAMPLER2D_AUTOREG(s_AuroraTexture);

// dir: view direction (+y = up), t: time in seconds
vec3 nlAuroraTex(vec3 dir, highp float t, float rain, float dayFactor) {
  float y = dir.y;
  float night = smoothstep(0.2, -0.2, dayFactor);
  float mask = night*night*(1.0 - 0.8*rain);
  if (y <= 0.015 || mask <= 0.0) {
    return vec3(0.0, 0.0, 0.0);
  }

  float az = atan2(dir.x, dir.z)*0.159155;
  highp float tt = t*NL_AURORA_TEX_SPEED;
  vec3 acc = vec3(0.0, 0.0, 0.0);

  for (int i = 0; i < NL_AURORA_TEX_LAYERS; i++) {
    float fi = float(i);

    // the whole curtain bends slowly
    float u0 = az*NL_AURORA_TEX_SCALE + fi*0.37 + tt*0.012*(1.0 + 0.3*fi);
    float bend = texture2DLod(s_AuroraTexture, vec2(u0*0.11 + 0.5 + tt*0.004, 0.31 + fi*0.17 + tt*0.003), 0.0).g - 0.5;
    float u = u0 + 0.63*bend;

    // patches: where this layer has aurora (gaps in between stay dark)
    vec3 w = texture2DLod(s_AuroraTexture, vec2(u*0.35, 0.5 + fi*0.13), 0.0).rgb;
    float cover = smoothstep(0.34, 0.74, w.r);

    // wavy bottom edge: slow swell from the texture plus three travelling ripples
    float wave = 0.288*(w.b - 0.5) + 0.063*sin(u*6.3 + tt*0.55 + fi)
               + 0.036*sin(u*15.0 - tt*0.9 + fi*2.0) + 0.018*sin(u*31.0 + tt*1.4);
    float edge = 0.14 + fi*0.05 + wave;

    // rays: a coarse and a fine octave, every ray has its own length and flickers
    vec2 rr = texture2DLod(s_AuroraTexture, vec2(u*NL_AURORA_TEX_RAY*3.0 + tt*0.006*(1.0 + fi), 0.17 + fi*0.2), 0.0).gr;
    float fineRay = texture2DLod(s_AuroraTexture, vec2(u*NL_AURORA_TEX_RAY*9.0 - tt*0.02, 0.63 + fi*0.2), 0.0).g;
    float rayV = pow(max(rr.x*(0.55 + 0.9*fineRay), 0.0001), 2.2);
    float clen = 0.7*(0.5 + 0.95*rr.y)*(1.0 - 0.08*fi);
    float shimmer = 0.78 + 0.22*sin(tt*1.6 + u*40.0 + fi*3.0 + fineRay*6.0);

    // vertical profile: bright rim on the bottom edge, fading out upwards
    float v = (y - edge)/clen;
    float vc = clamp(v, 0.0, 1.0);
    float prof = smoothstep(0.0, 0.04, v)*(1.0 - smoothstep(0.5, 1.0, v))*(pow(1.0 - vc, 0.9) + 1.4*exp(-14.0*vc));

    // colour: bottom colour (slightly greener in places) to top colour
    vec3 lowCol = mix(NL_AURORA_TEX_COL1, vec3(0.25, 1.0, 0.4), 0.35*w.g);
    vec3 col = mix(lowCol, NL_AURORA_TEX_COL2, smoothstep(0.0, 0.2, vc));

    acc += col*(cover*(0.1 + 0.9*rayV)*shimmer*prof/(1.0 + 0.3*fi));
  }

  return acc*(NL_AURORA_TEX*80.0*mask*smoothstep(0.015, 0.1, y));
}

#endif
#endif
