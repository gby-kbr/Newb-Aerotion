# Changelog

All notable changes to Newb Aerotion. Settings named here live in `src/newb/config.h`.
Older history: see the commit log.

## Unreleased

### Added
- **Volumetric clouds (cloud type 5)** and the new default. A thin cloud layer above the camera, ray marched in a few
  steps and lit by the sun (a faint blue light at night): soft self shadow, bright tops, darker undersides, warm light at sunrise and sunset.
  The shape comes from `CloudsVolTextures.png`, built from the supplied noise reference. Cheap by design: 6 steps,
  1 texture read per step (2 to 3 where there is cloud), no detail read while `NL_CLOUDV_EROSION` is 0.
  Settings: `NL_CLOUDV_STEPS`, `_COVER`, `_DENSITY`, `_THICKNESS`, `_HEIGHT`, `_SCALE`, `_EROSION`, `_SHADOW`,
  `_BRIGHTNESS`, `_AMBIENT`, `_SPEED`. Set `NL_CLOUD_TYPE 4` to go back to the bicubic clouds.
- **Milky Way** on the night sky (#22): a band of blue star clouds with dark dust lanes and irregular fine stars
  that exist only inside the band. Settings: `NL_MILKYWAY`, `_WIDTH`, `_DUST`, `_STARS`, `_COL1`, `_COL2`.
- **Texture aurora** (#19): layered, wavy curtains from one noise texture. Settings: `NL_AURORA_TEX*`.

### Changed
- `NL_CLOUD_TYPE` now defaults to 5 (volumetric). Types 0 to 4 are unchanged.
- Bicubic clouds (type 4) are drawn by the Clouds material (#15) and are no longer anchored in the world: the
  world anchored version covered the night sky and hid the aurora and the Milky Way, so it was reverted (#23).

### Fixed
- Caustics only appear under water (#20). Dry ground below sea level no longer gets them.
- Night vision works again (#21): new `NL_NIGHT_VISION_BOOST` adds light when night vision (or a raised gamma) is on.
  Mobs and held items are not affected by night vision yet.

### Notes
- None of the Aerotion shaders are compiled by CI, so every item above was checked in a WebGL2 harness or by review,
  not in the game.
