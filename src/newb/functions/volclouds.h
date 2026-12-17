#ifndef VOLCLOUDS_H
#define VOLCLOUDS_H

// Volumetric clouds (cloud type 5): a slab of cloud above the camera, ray marched in a few steps.
// Shape comes from one tileable noise texture (R = crisp detail, G = soft coverage, B = large soft structure).
// Cost per pixel: per step 1 texture read for the shape; only where there is cloud also 1 for the sun shadow and,
// if NL_CLOUDV_EROSION > 0, 1 for the crisp detail, forward scattering (silver lining), sky ambient.
// buffer: src/materials/Clouds/buffers/CloudsVolTexture.json (sampler name = s_ + buffer name)

#if NL_CLOUD_TYPE == 5

SAMPLER2D_AUTOREG(s_CloudsVolTexture);

// p: world position (xz) , h: height in the slab [0, 1], returns density [0, 1]
float nlCloudVDensity(vec2 xz, float h, vec2 wind, float nearF, bool withDetail) {
  vec2 uv = xz*NL_CLOUDV_SCALE + wind;
  vec3 s = texture2DLod(s_CloudsVolTexture, uv, 0.0).rgb;
  // far away only the soft structure is used (the crisp detail would shimmer)
  float shape = mix(s.b, mix(s.g, s.b, 0.55), nearF);
  // the soft far channel is brighter on average: a higher threshold keeps the same coverage near the horizon
  float thr = 0.62 - 0.55*NL_CLOUDV_COVER + 0.12*(1.0 - nearF);
  float body = smoothstep(0.0, 0.4, shape - thr);   // wide soft edge: smooth, fluffy shapes
  if (body <= 0.0) {
    return 0.0;
  }

  // flat bottom, rounded top that rises in the thick middle of a cloud
  float top = clamp(0.45 + 1.0*(shape - thr), 0.0, 1.0);
  float prof = smoothstep(0.0, 0.25, h)*(1.0 - smoothstep(top*0.45, top, h));

  // erosion: the crisp detail eats into the edges, a little more near the top
  float d = body*prof;
  if (withDetail && NL_CLOUDV_EROSION > 0.0) {
    float detail = texture2DLod(s_CloudsVolTexture, uv*3.7 + vec2(h*0.071, h*0.043), 0.0).g;
    d -= NL_CLOUDV_EROSION*nearF*(0.65 - detail)*(0.5 + 0.7*h);
  }
  return smoothstep(0.0, 0.55, d);
}

float nlCloudVHG(float cs, float g) {
  float g2 = g*g;
  return (1.0 - g2)/pow(1.0 + g2 - 2.0*g*cs, 1.5);
}

// dir: view direction (+y up), t: seconds, camXZ: camera position (clouds stay in the world),
// sunDir: direction to the sun (or moon at night), sunCol: light colour, ambCol: sky light colour,
// horCol: horizon colour, rain: [0, 1]. Returns colour + alpha (alpha blended over the sky)
vec4 nlVolumeClouds(vec3 dir, float t, vec2 camXZ, vec3 sunDir, vec3 sunCol, vec3 ambCol, vec3 horCol,
                    float rain, vec2 fragCoord) {
  if (dir.y < 0.02) {
    return vec4(0.0, 0.0, 0.0, 0.0);
  }

  float thick = NL_CLOUDV_THICKNESS;
  float t0 = NL_CLOUDV_HEIGHT/dir.y;
  float len = thick/max(dir.y, 0.1);
  float stepLen = len/float(NL_CLOUDV_STEPS);
  vec2 wind = vec2(0.010, 0.004)*NL_CLOUDV_SPEED*float(t);

  // dither the start of every ray: hides the layering of the few steps
  float jit = 0.5 + 0.6*(fract(52.9829189*fract(dot(fragCoord, vec2(0.06711056, 0.00583715)))) - 0.5);   // dither hides the step rings

  float nearF = smoothstep(0.05, 0.32, dir.y);
  float cs = dot(dir, sunDir);
  float phase = 0.35 + 0.65*min(nlCloudVHG(cs, 0.65), 4.0)*0.35 + 0.3*nlCloudVHG(cs, -0.25)*0.35;
  float sigma = NL_CLOUDV_DENSITY*(1.0 + 1.5*rain)*3.0/(float(NL_CLOUDV_STEPS)*max(dir.y, 0.12));
  float lightStep = thick*0.3;

  vec3 col = vec3(0.0, 0.0, 0.0);
  float trans = 1.0;

  for (int i = 0; i < NL_CLOUDV_STEPS; i++) {
    float f = (float(i) + jit)/float(NL_CLOUDV_STEPS);
    float h = f;
    vec3 pos = dir*(t0 + f*len);
    vec2 xz = pos.xz + camXZ;
    float d = nlCloudVDensity(xz, h, wind, nearF, nearF > 0.01);
    if (d > 0.004) {
      // how much of the sun reaches this point: one sample towards the sun
      float dl = 1.6*nlCloudVDensity(xz + sunDir.xz*lightStep, clamp(h + sunDir.y*lightStep/thick, 0.0, 1.0), wind, nearF, false);
      float sunVis = exp(-dl*NL_CLOUDV_SHADOW);
      // powder: dark thin edges facing away from the sun, bright thick middle
      float powder = 1.0 - 0.6*exp(-d*3.0);

      vec3 amb = ambCol*(0.45 + 0.55*h)*NL_CLOUDV_AMBIENT;
      vec3 litCol = sunCol*sunVis*phase*powder*NL_CLOUDV_BRIGHTNESS + amb;

      float od = d*sigma;
      float a = min(1.0 - exp(-od), 0.45);   // a step never gets opaque: the litCol colour is averaged over several steps
      col += trans*a*litCol;
      trans *= 1.0 - a;
      if (trans < 0.03) {
        break;
      }
    }
  }

  // far clouds near the horizon melt into the horizon colour
  float farF = 1.0 - smoothstep(0.03, 0.40, dir.y);
  float alpha = (1.0 - trans)*smoothstep(0.04, 0.22, dir.y);
  vec3 c = col/max(1.0 - trans, 0.0001);
  c = mix(c, horCol, 0.65*farF);
  return vec4(c, alpha);
}

// Complete cloud pass: picks light and sky colours from the time of day, then marches the clouds.
// dayFactor: [-1, 1], horCol / zenCol: sky colours, camXZ: camera position, t: seconds
vec4 nlVolumeCloudsMain(vec3 dir, float t, vec2 camXZ, vec3 sunDir, float dayFactor, vec3 horCol, vec3 zenCol, vec2 fragCoord) {
  float day = smoothstep(-0.12, 0.25, dayFactor);
  vec3 sunCol = mix(vec3(1.0, 0.50, 0.22), vec3(1.0, 0.95, 0.86), smoothstep(0.0, 0.4, sunDir.y))*day*2.4
              + vec3(0.20, 0.26, 0.45)*(1.0 - day)*0.5;
  // below the horizon the sun no longer lights the clouds: a faint blue light from a fixed high direction does
  vec3 lightDir = mix(vec3(0.0, 0.6, 0.8), sunDir, step(-0.06, dayFactor));

  // ambient light: a whitened mix of the sky colours
  vec3 amb = mix(horCol, zenCol, 0.45);
  amb = mix(vec3_splat(dot(amb, vec3(0.3, 0.55, 0.15))), amb, 0.55)*1.45 + vec3_splat(0.05*day);

  return nlVolumeClouds(dir, t, camXZ, lightDir, sunCol, amb, horCol, 0.0, fragCoord);
}

#endif

#endif
