# Changelog

All notable changes to Newb Aerotion since the pack was forked from Newb X. Settings named here live in
`src/newb/config.h`. Numbers in brackets are pull requests.

## Unreleased

### Added
- **Bicubic clouds anchored in the world** (#16 again, without the cloud mesh of #17). The layers sit at fixed heights
  below the cloud height of the game, and the noise is read at the world position where the view ray meets each layer
  (`CameraPosition.xz` + the hit point). The clouds stay where they are when the player moves, and the camera can be
  below, inside and above them. Same noise, colours and settings as before; the gap between two layers is
  `NL_CLOUD4_LAYER_SQUEEZE*80` blocks. They are still drawn on the full screen quad, so terrain hides them and from
  above they only show where there is no terrain. Not tested in the game: if the night sky (aurora, Milky Way) is
  covered again, this change is the cause and #17 was not.
- **Volumetric clouds (cloud type 5)** (#24), experimental and off by default (`NL_CLOUD_TYPE 5` turns them on). A thin cloud layer above the camera, ray marched in
  a few steps and lit by the sun (a faint blue light at night): soft self shadow, bright tops, darker undersides, warm
  light at sunrise and sunset. The shape comes from `CloudsVolTextures.png`, built from the supplied noise reference.
  Cheap by design: 6 steps, 1 texture read per step (2 to 3 where there is cloud), no detail read while
  `NL_CLOUDV_EROSION` is 0. Settings: `NL_CLOUDV_STEPS`, `_COVER`, `_DENSITY`, `_THICKNESS`, `_HEIGHT`, `_SCALE`,
  `_EROSION`, `_SHADOW`, `_BRIGHTNESS`, `_AMBIENT`, `_SPEED`.
- **Soft pastel dawn.** Peach horizon, pale gold around the sun and a lilac band between that and the pale blue top.
  New settings: `NL_DAWN_MID_COL` and `NL_DAWN_MID_WEIGHT` (the lilac band; weight 0.0 removes it), `NL_SUN_BLOOM`
  (the glow of the sky right around the sun, it was a fixed 17.0).
- **Milky Way** on the night sky (#22): a band of blue star clouds with dark dust lanes and irregular fine stars that
  exist only inside the band. Settings: `NL_MILKYWAY`, `_WIDTH`, `_DUST`, `_STARS`, `_COL1`, `_COL2`.
- **Texture aurora** (#19): layered, wavy curtains from one noise texture. Settings: `NL_AURORA_TEX*`.

### Changed
- `NL_CLOUD_TYPE` stays 4 (bicubic): the volumetric clouds looked wrong in the game (see `Reverted`), so they are not the default.
- Dawn defaults: `NL_DAWN_ZENITH_COL`, `NL_DAWN_HORIZON_COL`, `NL_DAWN_EDGE_COL` (pastel), `NL_DAWN_WIDTH` 0.8 and
  `NL_DAWN_HEIGHT` 0.8 (the glow reaches a bit wider and higher).
- **Godrays rebuilt.** The shafts now fan out from the real sun instead of a fixed point on the world x axis, so they
  follow the sun's height; softer edges, none in caves and under roofs. `NL_GODRAY` default 1.0 to 0.35 (the new
  shafts are stronger for the same value).
- Bicubic clouds (type 4) are drawn by the Clouds material (#15). An earlier world anchored version (#16 with the cloud mesh of #17)
  covered the night sky and hid the aurora and the Milky Way, so it was reverted (#23); only the anchoring is back now.

### Fixed
- Caustics only appear under water (#20). Dry ground below sea level no longer gets them.
- Night vision works again (#21): new `NL_NIGHT_VISION_BOOST` adds light when night vision (or a raised gamma) is on.
  Mobs and held items are not affected by night vision yet.

### Notes
- None of the Aerotion shaders are compiled by CI, so every item above was checked in a WebGL2 harness or by review,
  not in the game.

## 2026-11-16 to 2026-11-22

### Added
- **Dracore caustics** (#1) with an additive glow on the bright lines, `NL_CAUSTIC_GLOW` (#5).
- **The End sky** (direct commits, 11-16): beams rising from the void almost to the zenith, single colour streaks
  brighter than the sky, tinted base and fog. Streaks were made dimmer and wider (#3), then a little wider again (#7).
- **Cheaper wet ground** (#6): one uniform wet surface in rain, and the rain puddles in the End are fixed.
  Wet ground reflections are visible from above (#14).

### Changed
- Sky horizon gradient is smoother: falloff exponent 32 to 16 (#4).
- Performance pass with identical visuals (#7).
- Bicubic clouds moved from the Sky material to the Clouds material (#15).

### Reverted
- Volumetric clouds as the default (this release): in the game they looked wrong, with black sky around them.
- The sky gradient and dawn spread experiments of #1 and #2 (#3).
- All sun halo experiments (#8 to #13) were removed again (#14): the sun and its glow are as before.
- Clouds anchored in the world (#16) and drawn on the cloud mesh (#17), reverted in #23.
