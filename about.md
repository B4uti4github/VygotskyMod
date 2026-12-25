# Vygotsky

Vygotsky is a Geometry Dash mod for Geode 6.1.0 and Geometry Dash 2.2091 on Windows and Android. It was vibecoded with AI assistance.

## How it works

- The mod collects enabled start positions while the level loads and sorts them from left to right.
- Each player-one death is grouped into a 30-unit horizontal segment. For every segment the current attempt reached, it records whether the player advanced through the entire segment before dying.
- A segment's decimal pass rate is `attempts passed / attempts reached`, from `0.0` to `1.0`. After at least two attempts reach a segment, the mod selects the segment with the lowest rate and practices it from the closest start position at or before that segment.
- Until there is enough data, it uses the start position before the latest death. Statistics are kept in memory for the current level and are cleared when that level is left.

This is an attempt-based estimate, not a prediction: runs that do not reach a segment do not affect that segment's pass rate.

## Build and releases

GitHub Actions builds Windows, Android 32-bit, and Android 64-bit packages on pushes, pull requests, and manual runs. Pushing a version tag such as `v1.1.0` also publishes a GitHub Release containing the combined `.geode` package.

## Credits and licensing

- Credit to capeling for the original Startpos Switcher.
- This repository does not include a `LICENSE` file, and the original Startpos Switcher's license is not identified in the project materials. No license or relicensing permission for either project is implied here; check with the respective rights holders before reusing or redistributing their code.
- Geode and `geode.node-ids` are external dependencies and remain under their own licenses. They are not relicensed by this project.