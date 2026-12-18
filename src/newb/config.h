#ifndef NL_CONFIG_H
#define NL_CONFIG_H

/* Color correction */
#define NL_TONEMAP_TYPE 3              // 1:Exponential, 2:Reinhard, 3:Extended Reinhard, 4:ACES
#define NL_GAMMA 1.30                  // 0.3 low ~ 2.0 high
#define NL_EXPOSURE 1.10               // [toggle] 0.5 dark ~ 3.0 bright
#define NL_SATURATION 1.20             // [toggle] 0.0 grayscale ~ 4.0 super saturated
//#define NL_TINT                      // [toggle] enable light/dark tone tinting
#define NL_TINT_LOW  vec3(1.0,1.0,1.0) // color tint for dark tone
#define NL_TINT_HIGH vec3(1.0,1.0,1.0) // color tint for light tone

/* Lighting */
#define NL_SUNLIGHT_INTENSITY   3.9  // 1.0 weak ~ 5.0 bright
#define NL_TORCHLIGHT_INTENSITY 1.5 // 0.5 weak ~ 3.0 bright
#define NL_SHADOW_INTENSITY     0.0  // 0.0 no shadow ~ 1.0 strong shadow
#define NL_MIN_LIGHTING_BOOST   0.05  // 1.0 minimal lighting boost for dark areas ~ 3.0 brighter dark areas
#define NL_NIGHT_VISION_BOOST   3.0   // 0.0 no effect ~ 3.0 strong, brightness added when night vision (or a raised gamma) is on; almost zero at normal brightness
//#define NL_BLINKING_TORCH  // [toggle] flickering light
//#define NL_CLOUD_SHADOW      // [toggle] cloud shadow (simple clouds only)

/* The End detection: must equal the air fog_color in assets/fogs/the_end_fog_setting.json (#302044 = 48,32,68) */
#define NL_END_FOG_COL vec3(48.0,32.0,68.0) // 0-255 per channel

/* Ambient light for nether/end */
#define NL_NETHER_AMBIENT vec3(3.0,2.16,1.89)
#define NL_END_AMBIENT    vec3(1.98,1.25,2.3)

/* Sun/moon light color */
#define NL_DAWN_SUNLIGHT_COL   vec3(1.0,0.7,0.15)
#define NL_NOON_SUNLIGHT_COL   vec3(1.0,0.75,0.68)
#define NL_NIGHT_MOONLIGHT_COL vec3(0.002,0.0045,0.052)

/* Torch colors */
#define NL_OVERWORLD_TORCH_COL  vec3(1.0,0.58,0.35)
#define NL_UNDERWATER_TORCH_COL vec3(1.0,0.58,0.35)
#define NL_NETHER_TORCH_COL     vec3(1.0,0.58,0.35)
#define NL_END_TORCH_COL        vec3(1.0,0.58,0.35)

/* Fog */
#define NL_FOG 1.0                // [toggle] 0.1 subtle ~ 1.0 blend with sky completely
#define NL_MIST_DENSITY 1.0      // 0.0 no mist ~ 1.0 misty
#define NL_RAIN_MIST_OPACITY 1.0 // [toggle] 0.04 very subtle ~ 0.5 thick rain mist blow
#define NL_CLOUDY_FOG 0.4         // [toggle] 0.0 subtle - 0.8 dense fog clouds

/* Sky */
#define NL_SKY_VOID_FACTOR     0.5
#define NL_SKY_VOID_DARKNESS   0.0
#define NL_SKY_RAIN_MIX_FACTOR 1.0

/* Sky colors - zenith=top, horizon=bottom */
#define NL_DAWN_ZENITH_COL   vec3(0.20,0.42,0.92)  // pale blue at the top
#define NL_DAWN_MID_COL      vec3(1.55,1.00,1.70)  // lilac band between the blue and the horizon
#define NL_DAWN_MID_WEIGHT   1.0                   // 0.0 no lilac band (blue meets the horizon colour directly) ~ 1.0 full band
#define NL_DAWN_HORIZON_COL  vec3(3.30,1.90,1.15)  // peach band at the horizon
#define NL_DAWN_EDGE_COL     vec3(3.70,2.80,1.80)  // pale gold core near the sun
#define NL_DAWN_SPREAD 1.0       // 0.0 off ~ 1.0 full spread
#define NL_DAWN_EDGE_SPREAD 1.0  // 0.0 zenith stays blue ~ 1.0 whole sky tinted
#define NL_DAWN_WIDTH 0.8       // sideways reach: 2.0 tight ~ 0.4 very wide
#define NL_DAWN_HEIGHT 0.8      // upward reach: 2.0 low ~ 0.7 very high
#define NL_SUN_BLOOM 9.0        // 0.0 no bloom ~ 30.0 strong, glow of the sky right around the sun (17.0 was the old fixed value)

#define NL_DAY_ZENITH_COL    vec3(0.2,1.2,2.8)
#define NL_DAY_HORIZON_COL   vec3(0.25,1.6,2.4)
#define NL_DAY_EDGE_COL      vec3(1.2,2.0,2.5)

#define NL_NIGHT_ZENITH_COL  vec3(0.004,0.040,0.250)
#define NL_NIGHT_HORIZON_COL vec3(0.004,0.095,0.340)
#define NL_NIGHT_EDGE_COL    vec3(0.006,0.160,0.520)

#define NL_RAIN_ZENITH_COL   vec3(0.175,0.175,0.175)
#define NL_RAIN_HORIZON_COL  vec3(0.35,0.35,0.35)

#define NL_END_ZENITH_COL    vec3(0.010,0.006,0.035)  // deep indigo, also the fog color at the top
#define NL_END_HORIZON_COL   vec3(0.075,0.035,0.150)  // dark violet, also the fog color low

/* End sky streaks */
#define NL_END_STREAK 1.1                              // 0.0 off ~ 2.0 bright streaks
#define NL_END_STREAK_COL vec3(0.36,0.26,0.62)         // soft lavender

/* blackhole at the end */
#define NL_BLACKHOLE                         // [toggle] enable blackhole in endsky
#define NL_BH_COL_LOW vec3(0.0,0.0,0.0)      // hole color
#define NL_BH_COL_HIGH vec3(0.25,0.21,0.4)   // spiral ring color
#define NL_BH_DIST 1.9                     // blackhole size: 5.0 tiny - 0.5 massive
#define NL_BH_SPEED 0.6                      // spiral rotation speed

/* Rainbow */
//#define NL_RAINBOW           // [toggle] enable rainbow in sky
#define NL_RAINBOW_CLEAR 0.0 // 0.3 subtle ~ 1.0 bright during clear weather
#define NL_RAINBOW_RAIN  0.4 // 0.3 subtle ~ 1.0 bright during rain weather

/* Ore glow intensity */
#define NL_GLOW_TEX 3.5          // 0.4 weak ~ 8.0 bright
#define NL_GLOW_SHIMMER 1.0      // [toggle] 0.1 subtle ~ 1.0 100% shimmer
#define NL_GLOW_SHIMMER_SPEED 1.0 // 0.5 slow - 2.0 fast
//#define NL_GLOW_LEAK 0.6        // [toggle] 0.08 subtle ~ 1.0 100% brightness of NL_GLOW_TEX

/* Waving */
#define NL_PLANTS_WAVE 0.05    // [toggle] 0.02 gentle ~ 0.4 violent
#define NL_LANTERN_WAVE 0.16   // [toggle] 0.05 subtle ~ 0.4 large swing
#define NL_WAVE_SPEED 2.4      // 0.5 slow wave ~ 5.0 very fast wave
#define NL_EXTRA_PLANTS_WAVE // [toggle] !dont use! wave using texture coords (1.21.0 vanilla 2048x1024)
#define NL_WAVE_RANGE 13.0     // 6.0 upto 6 blocks ~ 32.0 upto 32 blocks away (slower)

/* Water */
#define NL_WATER_TRANSPARENCY 0.2 // 0.0 transparent ~ 1.0 normal
#define NL_WATER_BUMP 0.05        // 0.001 plain ~ 0.2 bumpy water
#define NL_WATER_WAVE_SPEED  0.7  // 0.2 calm ~ 2.0 turbulent
#define NL_WATER_TEX_OPACITY 0.0  // 0.0 plain water ~ 1.0 vanilla water texture
#define NL_WATER_WAVE             // [toggle] wave effect
//#define NL_WATER_REFL_MASK      // [toggle] fake water reflection mask
#define NL_WATER_TINT vec3(0.45,1.4,1.3)

/* Underwater */
#define NL_UNDERWATER_BRIGHTNESS 2.5        // 0.0 dark ~ 3.0 bright
#define NL_CAUSTICS 2.0                     // 0.0 off ~ 2.0 strong, light pattern on the sea floor, seen from above and under water
#define NL_CAUSTIC_GLOW 2.0                 // 0.0 off ~ 2.0 strong, extra light on the bright caustic lines
#define NL_UNDERWATER_WAVE 0.05               // [toggle] 0.02 subtle ~ 0.6 super wave
#define NL_UNDERWATER_TINT vec3(2.0,1.9,1.6) // fog tint color when underwater
#define NL_UNDERWATER_FOG 0.2               // [toggle] 1.0 original ~ 0.0 no fog underwater (lower = thinner fog, underwater only)

/* Cloud type */
#define NL_CLOUD_TYPE 4 // 0:vanilla, 1:soft, 2:rounded, 3:realistic, 4:bicubic, 5:volumetric (experimental)

/* Vanilla cloud settings - make sure to remove clouds.png when using this */
#define NL_CLOUD0_THICKNESS 1.5     // 0.5 slim ~ 8.0 fat
#define NL_CLOUD0_RAIN_THICKNESS 3.3 // 0.5 slim ~ 8.0 fat
#define NL_CLOUD0_OPACITY 1.0       // 0.0 invisible ~ 1.0 opaque
//#define NL_CLOUD0_MULTILAYER         // [toggle] extra cloud layer

/* Soft cloud settings */
#define NL_CLOUD1_SCALE vec2(0.016, 0.022) // 0.003 large ~ 0.2 tiny
#define NL_CLOUD1_DEPTH 1.3                // 0.0 no bump ~ 10.0 large bumps
#define NL_CLOUD1_SPEED 0.04               // 0.0 static ~ 0.4 fast moving
#define NL_CLOUD1_DENSITY 0.54             // 0.1 less clouds ~ 0.8 more clouds
#define NL_CLOUD1_OPACITY 0.9              // 0.0 invisible ~ 1.0 opaque

/* Rounded cloud settings */
#define NL_CLOUD2_THICKNESS 2.1            // 0.5 slim ~ 5.0 fat
#define NL_CLOUD2_RAIN_THICKNESS 2.5       // 0.5 slim ~ 5.0 fat
#define NL_CLOUD2_STEPS 5                  // 3 low quality ~ 16 high quality
#define NL_CLOUD2_SCALE vec2(0.033, 0.033) // 0.003 large ~ 0.3 tiny
#define NL_CLOUD2_SHAPE vec2(0.5, 0.4)     // 0.0 round ~ 1.0 box vec2(horizontal shape, vertical shape)
#define NL_CLOUD2_DENSITY 25.0             // 1.0 blurry ~ 100.0 sharp
#define NL_CLOUD2_VELOCITY 0.8             // 0.0 static ~ 4.0 very fast
//#define NL_CLOUD2_LAYER2                      // [toggle] extra cloud layer
#define NL_CLOUD2_LAYER2_OFFSET 143.0           // 30.0 near ~ 300.0 very high
#define NL_CLOUD2_LAYER2_THICKNESS 2.5          // 0.7 slim ~ 5.0 fat
#define NL_CLOUD2_LAYER2_RAIN_THICKNESS 3.0     // 0.7 slim ~ 5.0 fat
#define NL_CLOUD2_LAYER2_STEPS 3                // 3 low quality ~ 16 high quality
#define NL_CLOUD2_LAYER2_SCALE vec2(0.03, 0.03) // 0.003 large ~ 0.3 tiny
#define NL_CLOUD2_LAYER2_SHAPE vec2(0.5, 0.4)   // 0.0 round ~ 1.0 box vec2(horizontal shape, vertical shape)
#define NL_CLOUD2_LAYER2_DENSITY 25.0           // 1.0 blurry ~ 100.0 sharp
#define NL_CLOUD2_LAYER2_VELOCITY 0.8           // 0.0 static ~ 4.0 very fast

/* Realistic cloud settings */
#define NL_CLOUD3_SCALE vec2(0.03, 0.03) // 0.003 large ~ 1.0 tiny
#define NL_CLOUD3_SPEED 0.005            // 0.0 static ~ 4.0 fast moving
#define NL_CLOUD3_SHADOW 0.9             // 0.1 subtle ~ 1.0 dark
#define NL_CLOUD3_SHADOW_OFFSET 0.3      // 0.05 minimal ~ 1.0 large

/* Bicubic cloud settings (drawn by the Clouds material, replaces the vanilla clouds) */
#define NL_CLOUD4_NOISE_TEX           // [toggle] noise from texture (1 read) instead of math
#define NL_CLOUD4_NOISE_CELLS 16.0    // voronoi cells of the texture (do NOT change without regenerating it)
#define NL_CLOUD4_LAYERS 6           // layers = volume and cost (4 ~ 12). Mobile: 5
#define NL_CLOUD4_LOD_Y 0.065          // fewer octaves near the horizon (0.04 faithful ~ 0.08 fast)
#define NL_CLOUD4_SCALE 1.25           // higher = smaller clouds
#define NL_CLOUD4_DENSITY 1.20         // higher = FEWER clouds (1.2 many ~ 2.4 few)
#define NL_CLOUD4_SPEED 0.05           // wind speed
#define NL_CLOUD4_LAYER_SQUEEZE 0.025 // layer separation (volume)
#define NL_CLOUD4_AMBIENT_MIX 0.15     // how much lower layers darken (0.0 ~ 1.0)
#define NL_CLOUD4_BRIGHTNESS 2.0      // brightness of the lit side
#define NL_CLOUD4_HORIZON_FADE 1.00    // clouds fade out up to this height

/* Volumetric cloud settings (type 5: a thin ray marched cloud layer above the camera, lit by the sun) */
#define NL_CLOUDV_STEPS 6           // quality and cost (4 fast ~ 12 smooth). Mobile: 5 ~ 6
#define NL_CLOUDV_COVER 0.55        // 0.1 few clouds ~ 1.0 overcast
#define NL_CLOUDV_DENSITY 1.8       // 0.5 thin and see-through ~ 3.0 thick and white
#define NL_CLOUDV_THICKNESS 24.0    // blocks, 8 very flat ~ 100 puffy
#define NL_CLOUDV_HEIGHT 150.0      // blocks above the camera
#define NL_CLOUDV_SCALE 0.0007      // 0.0003 huge clouds ~ 0.003 small clouds
#define NL_CLOUDV_EROSION 0.0       // 0.0 smooth (cheapest) ~ 1.0 ragged edges (one more texture read)
#define NL_CLOUDV_SHADOW 1.2        // 0.0 flat ~ 4.0 dark undersides
#define NL_CLOUDV_BRIGHTNESS 2.1    // brightness of the sunlit side
#define NL_CLOUDV_AMBIENT 1.0       // brightness of the sky light
#define NL_CLOUDV_SPEED 0.2         // 0.0 still ~ 2.0 fast wind

/* Aurora settings */
//#define NL_AURORA 1.2           // [toggle] 0.4 dim ~ 4.0 very bright
#define NL_AURORA_VELOCITY 0.03 // 0.0 static ~ 0.3 very fast
#define NL_AURORA_SCALE 0.04    // 0.002 large ~ 0.4 tiny
#define NL_AURORA_WIDTH 0.18    // 0.04 thin line ~ 0.4 thick lines
#define NL_AURORA_COL1 vec3(0.1,1.0,0.0)
#define NL_AURORA_COL2 vec3(0.1,0.0,1.0)

//#define NL_CLOUD_AURORA_REFLECTION // [toggle] simple clouds/aurora reflection

/* Texture aurora (night sky, uses the noise buffer AuroraTexture in the Sky material) */
#define NL_AURORA_TEX 0.022           // [toggle] 0.008 dim ~ 0.08 very bright
#define NL_AURORA_TEX_SPEED 0.4       // 0.0 static ~ 3.0 very fast (wave and ray movement)
#define NL_AURORA_TEX_LAYERS 4        // 1 ~ 6 curtain layers, each costs 4 texture reads
#define NL_AURORA_TEX_SCALE 2.0       // higher = more and narrower curtains around the sky
#define NL_AURORA_TEX_RAY 2.0         // higher = denser vertical rays
#define NL_AURORA_TEX_COL1 vec3(0.15,0.90,0.80) // bottom edge colour
#define NL_AURORA_TEX_COL2 vec3(0.45,0.25,1.00) // upper part colour

/* Milky Way (night sky, uses the noise buffer MilkyWayTexture in the Sky material) */
#define NL_MILKYWAY 0.55              // [toggle] 0.2 dim ~ 1.0 very bright
#define NL_MILKYWAY_WIDTH 0.30        // 0.12 thin ~ 0.6 wide band
#define NL_MILKYWAY_DUST 0.70         // 0.0 no dark lanes ~ 1.0 strong dark lanes
#define NL_MILKYWAY_STARS 1.4         // 0.0 no fine stars ~ 2.0 many
#define NL_MILKYWAY_COL1 vec3(0.016,0.188,0.659) // outer glow colour
#define NL_MILKYWAY_COL2 vec3(0.125,0.627,1.0)   // bright core colour

/* Chunk loading slide in animation */
//#define NL_CHUNK_LOAD_ANIM 100.0 // [toggle] -600.0 fall from top ~ 600.0 rise from bottom

/* Sun/Moon */
#define NL_SUN_SIZE  3.2          // 0.3 tiny ~ 4.0 massive
#define NL_MOON_SIZE 3.0          // 0.3 tiny ~ 4.0 massive
#define NL_SUN_PATH_YAW    0.0 //
#define NL_MOON_PATH_YAW   0.0 //
#define NL_SUN_PATH_TILT   0.0 //
#define NL_MOON_PATH_TILT  0.0 //
#define NL_SUN_TILT        0.0 // 0.0 no tilt ~ 90.0 tilt of 90 degrees
#define NL_MOON_TILT       0.0 // 0.0 no tilt ~ 90.0 tilt of 90 degrees

/* Sun glow shape: the glow around the sun follows the (square) sun texture */
#define NL_SUN_GLOW_SHAPE 6.0 // [toggle] 2.0 round ~ 5.0 rounded square ~ 12.0 square. Sun only, the moon keeps the round glow

/* Fake godrays during sunrise/sunset */
#define NL_GODRAY 0.35    // [toggle] 0.1 low ~ 1.0 strong. Shafts fan out from the sun and show on terrain and fog

/* Sky reflection */
//#define NL_GROUND_REFL 0.0       // [toggle] 0.2 slightly reflective ~ 1.0 fully reflect sky
#define NL_GROUND_RAIN_WETNESS 1.0 // 0.0 no wetness ~ 1.0 fully wet blocks when raining
#define NL_GROUND_RAIN_PUDDLES 1.0 // 0.0 normal wet ground ~ 1.0 fully wet, glossy surface in rain (same everywhere, very cheap)
#define NL_GROUND_RAIN_REFL 0.10 // reflection of wet ground seen from straight above: 0.03 faint (only visible at grazing angles) ~ 0.2 strong

/* Entity (Actor, ItemInHand) */
#define NL_ENTITY_BRIGHTNESS     0.1 // 0.1 dark ~ 1.6 bright
//#define NL_ENTITY_EDGE_HIGHLIGHT 0.3 // [toggle] 0.0 no highlight ~ 1.6 bright highlight

/* Weather particles */
//#define NL_WEATHER_SPECK 0.6         // [toggle] 0.0 vanilla texture ~ 1.0 soft speck
#define NL_WEATHER_RAIN_SLANT 1.0      // 1.0 minimal ~ 8.0 violent
#define NL_WEATHER_PARTICLE_SIZE 0.5   // 0.5 tiny ~ 4.0 large

/* Lava effects */
//#define NL_LAVA_NOISE            // [toggle] darken lava in certain regions
#define NL_LAVA_NOISE_BUMP 0.4 // [toggle] 0.1 subtle ~ 0.8 massive waves
#define NL_LAVA_NOISE_SPEED 0.2  // 0.0 still ~ 0.8 fast

#ifdef LOW
  // reduced values
  #undef NL_FOG

  #undef NL_MIST_DENSITY
  #define NL_MIST_DENSITY 0.0

  #undef NL_RAIN_MIST_OPACITY
  #undef NL_CLOUDY_FOG

  #undef NL_CLOUD_TYPE
  #define NL_CLOUD_TYPE 0

  #undef NL_GLOW_TEX
  #define NL_GLOW_TEX 2.2

  #undef NL_GLOW_SHIMMER

  #undef NL_PLANTS_WAVE
  #undef NL_LANTERN_WAVE
  #undef NL_EXTRA_PLANTS_WAVE

  #undef NL_WATER_BUMP
  #define NL_WATER_BUMP 0.0

  #undef NL_UNDERWATER_WAVE

  #undef NL_GROUND_RAIN_WETNESS
  #define NL_GROUND_RAIN_WETNESS 0.0

  #undef NL_GROUND_RAIN_PUDDLES
  #define NL_GROUND_RAIN_PUDDLES 0.0

  #undef NL_LAVA_NOISE_BUMP
  #undef NL_GODRAY
  #undef NL_WATER_WAVE
#endif

#endif
