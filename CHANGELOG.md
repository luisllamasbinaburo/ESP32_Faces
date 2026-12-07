# Changelog

## 3.0.0

Eyes drawn with splines.

- Each eye is an `EyeShape`: 8 control points with a position and a roundness (0 = sharp corner,
  1 = smooth). Corners are quadratic splines from [SplineLib](https://github.com/luisllamasbinaburo/Arduino-Spline),
  now a dependency.
- Any shape morphs smoothly into any other one, including the roundness of each corner.
- All 18 emotions redrawn, and 6 new ones: `Love`, `Wince`, `Wink`, `Content`, `Starstruck`, `Dazed`.
- Custom eyes: `face.GoToShape(shape)` / `face.GoToShape(right, left)`, helpers `EyeQuad()` and
  `EyeEllipse()`, built-in shapes `Shape_...` in `EyeShapes.h`.
- Idle motion per eye (`Eye::Motion`): breathing, bouncing and circles.
- New examples: `Custom_Shapes` and `Benchmark`.
- Simulator records the control points animation and downloads SplineLib by itself.
- Breaking: `EyeConfig`, `Preset_...`, `EyeTransition`, `EyeTransformation`, `EyeVariation`,
  `EyeBlink` and `Animations.h` were removed. See "Upgrading from version 2" in the README.

## 2.0.0

- Display independent: `FaceCanvas` with adapters for U8g2, Adafruit GFX and TFT_eSPI / M5GFX / LovyanGFX sprites.
- Landscape coordinates, `LookAt` with positive x to the right.
- PC simulator, new examples and README.

## 1.0.0

- First version for the M5StickC.
