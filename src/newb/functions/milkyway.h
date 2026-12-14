#ifndef MILKYWAY_H
#define MILKYWAY_H

// Milky Way: a tilted band of glowing star clouds with dark dust lanes, drawn on the sky dome (Sky material).
// Built from one tileable noise texture, mapped in "band space" (longitude along the band, latitude across it).
// Texture channels: R = large cloud structure, G = dust lanes (ridged), B = fine granularity.
// buffer: src/materials/Sky/buffers/MilkyWayTexture.json (sampler name = s_ + buffer name)

#ifdef NL_MILKYWAY

SAMPLER2D_AUTOREG(s_MilkyWayTexture);

// one grid of stars. r0, r1, r2: rotation of the grid (so rows do not line up between layers), dens: chance per cell
vec3 nlMilkyWayStars(vec3 dir, vec3 r0, vec3 r1, vec3 r2, float scale, float dens) {
  vec3 q = vec3(dot(dir, r0), dot(dir, r1), dot(dir, r2))*scale;
  vec3 cell = floor(q);
  vec3 rnd = hash33(cell);
  vec3 rnd2 = hash33(cell + 17.3);
  vec3 centre = 0.3 + 0.4*rnd2;                               // star sits anywhere inside its cell, never cut by the edge
  float radius = mix(0.09, 0.26, rnd2.x*rnd2.x);              // mostly tiny, a few bigger
  float pt = 1.0 - smoothstep(radius*0.4, radius, length(fract(q) - centre));
  float bright = 0.25 + 2.4*rnd.y*rnd.y*rnd.y;                // many faint, few bright
  vec3 tint = mix(vec3(0.70, 0.85, 1.0), vec3(1.0, 0.90, 0.75), step(0.85, rnd2.z));
  return tint*pt*bright*step(1.0 - dens, rnd.x);
}

// dir: view direction (+y = up), dayFactor: [-1, 1], rain: [0, 1]
vec3 nlMilkyWay(vec3 dir, float rain, float dayFactor) {
  float night = smoothstep(0.1, -0.3, dayFactor);
  float mask = night*night*(1.0 - 0.85*rain)*smoothstep(0.0, 0.22, dir.y);
  if (mask <= 0.0) {
    return vec3(0.0, 0.0, 0.0);
  }

  // band frame: n is the normal of the plane the band lies in, a and b span the plane
  vec3 n = normalize(vec3(0.62, 0.30, 0.72));
  vec3 a = normalize(cross(vec3(0.0, 1.0, 0.0), n));
  vec3 b = cross(n, a);
  float lon = atan2(dot(dir, b), dot(dir, a))*0.159155;      // turns around the band
  float lat = asin(clamp(dot(dir, n), -1.0, 1.0));           // radians away from the band centre line

  // texture coordinates: 6 copies around the band (whole numbers keep the seam at lon = +-0.5 invisible), same scale across
  float tiles = 6.0;
  vec2 p = vec2(lon*tiles, lat*tiles*0.159155);

  vec3 big = texture2DLod(s_MilkyWayTexture, p*0.5 + vec2(0.13, 0.41), 0.0).rgb;
  vec3 mid = texture2DLod(s_MilkyWayTexture, p*2.0 + vec2(0.57, 0.08), 0.0).rgb;
  vec3 fine = texture2DLod(s_MilkyWayTexture, p*5.0 + vec2(0.31, 0.77), 0.0).rgb;

  // the band meanders and changes width along its length; a bright bulge sits at one place
  float meander = (big.r - 0.5)*0.30 + (mid.b - 0.5)*0.06;
  float widthMod = 0.55 + 0.9*texture2DLod(s_MilkyWayTexture, vec2(lon*2.0 + 0.2, 0.9), 0.0).r;
  float bulge = exp(-(fract(lon - 0.18 + 0.5) - 0.5)*(fract(lon - 0.18 + 0.5) - 0.5)*18.0);
  float w = NL_MILKYWAY_WIDTH*widthMod*(0.75 + 0.6*bulge);
  float d = (lat + meander)/w;

  float core = exp(-d*d*1.6);
  float halo = exp(-d*d*0.30);

  // dust lanes cut into the bright core
  float dust = smoothstep(0.30, 1.05, mid.g*0.5 + big.g*0.6 + fine.g*0.1 - 0.15*abs(d));
  float lane = 1.0 - NL_MILKYWAY_DUST*dust*smoothstep(1.6, 0.0, abs(d));

  // glow: cloudy structure inside the band
  float clouds = 0.85 + 0.5*big.r + 0.2*mid.r + 0.22*(fine.b - 0.5);
  float glow = (0.26*halo + 1.0*core*clouds)*(0.7 + 0.7*bulge)*lane;

  vec3 colOuter = NL_MILKYWAY_COL1;
  vec3 colCore = NL_MILKYWAY_COL2;
  vec3 col = mix(colOuter, colCore, smoothstep(0.0, 0.9, core*clouds*lane));
  vec3 res = col*glow;

  // unresolved stars: only inside the band, clustered along its cloud structure; two grids at different scales
  // and orientations, every star has its own position, size, brightness and tint, so no pattern shows
  float inBand = smoothstep(0.08, 0.6, core)*lane;
  float clump = smoothstep(0.15, 0.85, 0.6*big.r + 0.5*mid.r + 0.4*fine.b);
  float starDens = inBand*(0.25 + 1.5*clump);
  vec3 stars = nlMilkyWayStars(dir, vec3(0.36, 0.48, -0.80), vec3(-0.80, 0.60, 0.0), vec3(0.48, 0.64, 0.60), 70.0, 0.55*starDens)
             + nlMilkyWayStars(dir, vec3(0.80, 0.0, 0.60), vec3(-0.36, 0.80, 0.48), vec3(-0.48, -0.60, 0.64), 150.0, 0.9*starDens);
  res += stars*NL_MILKYWAY_STARS;

  return res*mask*NL_MILKYWAY;
}

#endif

#endif
