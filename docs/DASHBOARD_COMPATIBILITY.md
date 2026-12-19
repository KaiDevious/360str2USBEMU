# Dashboard Compatibility Tracking

**No Dashboard version has been verified in 360str2EMU yet.** The entries below are test targets and external reference points, not compatibility claims.

## Test record template

For every test, record:

- 360str2EMU commit SHA and build configuration.
- Dashboard version/build number and executable used (`dash.xex` or `$flash_dash.xex`).
- Whether the XEX loaded, guest execution began, and the shell rendered.
- Whether text/fonts, graphics, audio, controller input, profiles, and shell navigation worked.
- Whether XAM URI actions, sign-in, settings, and title launching worked.
- The exact relevant emulator settings (including whether `protect_zero` was changed).
- The first error or crash and the corresponding log excerpt.

Do not mark a version as working merely because the process opened or the XEX loader returned success.

## Initial test matrix

| Dashboard target | External reference | 360str2EMU status |
| --- | --- | --- |
| 1888 (Blades) | [Xenia Canary guide](https://github.com/xenia-canary/xenia-canary/wiki/Dashboard) | Not tested |
| 9199 (NXE) | [Dashboard demonstration](https://www.youtube.com/watch?v=juPvZcX0DRU) | Not tested |
| 12581 (NXE Kinect) | [Dashboard demonstration](https://www.youtube.com/watch?v=juPvZcX0DRU) | Not tested |
| 13604 | [Xenia Canary guide](https://github.com/xenia-canary/xenia-canary/wiki/Dashboard) | Not tested |
| 14448 | [Metro Dashboard demonstration](https://www.youtube.com/watch?v=yQdHtwIOQJg) | Not tested |
| 14699 | [Dashboard demonstrations](https://www.youtube.com/watch?v=yQdHtwIOQJg) | Not tested |
| 15574 | [Metro Dashboard demonstration](https://www.youtube.com/watch?v=yQdHtwIOQJg) | Not tested |
| 16091 beta | [Metro Dashboard demonstration](https://www.youtube.com/watch?v=yQdHtwIOQJg) | Not tested |
| 17559 | [Metro Dashboard demonstration](https://www.youtube.com/watch?v=yQdHtwIOQJg) | Not tested |

## Known limitations from external testing

- Dashboard compatibility varies by Xenia Canary revision and Dashboard build.
- Some XAM shell URI functions are incomplete, leaving menus or navigation actions unusable.
- Font/rendering issues have been reported on later Metro builds.
- Demonstrations of Dashboard execution do not establish that launching games from the Dashboard works.
- Some configurations use `protect_zero = false`; treat this as a diagnostic workaround to test, not a universal requirement.

## Test sequence

1. Build the current 360str2EMU branch and record the exact commit.
2. Test the oldest target first, using user-supplied extracted files.
3. Capture startup logs and distinguish XEX load success from actual guest execution.
4. Repeat with one Dashboard version at a time; do not mix files from different versions.
5. Record each result here before changing HLE behavior.
