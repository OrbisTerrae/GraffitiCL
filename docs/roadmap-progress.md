# Roadmap implementation status

Updated: 2026-12-15

This file records the current implementation and review state so work can resume without relying on chat history.

## Current GitHub work

Two pull requests are open in `OrbisTerrae/GraffitiCL`:

1. [PR #1 — Use GPS timing for speed and stops](https://github.com/OrbisTerrae/GraffitiCL/pull/1)
   - Branch: `roadmap/elapsed-time-speed`
   - Current head: `4ce870d`
   - Changes smoothed speed to use distance over actual sample elapsed time, parses DJI SRT cue start/stop times for GPS offsets and clip duration, and detects stops by elapsed stationary time (8 seconds minimum).
   - The existing small movement threshold is retained. The supplied DJI SRT has one-second cues and quantized GPS coordinates, so a larger movement radius could mistake GPS cell changes for actual travel.

2. [PR #2 — Fit KML previews to route timing and bounds](https://github.com/OrbisTerrae/GraffitiCL/pull/2)
   - Branch: `roadmap/kml-preview`
   - Based on PR #1's head `4ce870d`; the initial KML commit is `0a7c388`, followed by the handoff-document commit.
   - Stacked on PR #1 (its base is `roadmap/elapsed-time-speed`). It fixes KML duration reporting, adds average and maximum speed, centers the initial view on route bounds, and samples the route tour by media time.

PR #1 should merge before PR #2; then retarget PR #2 to `master`. Neither PR is merged yet.

## Validation already run

- `make test` passes on the current stacked changes. It checks known GoPro highlight counts and offsets, duration/frame rate, merged clip timing, and the one-second FCPXML overlay cadence.
- DJI SRT smoke check: 728 timed GPX points in nondecreasing order; 17 stop placemarks were found from repeated low-resolution positions.
- KML smoke check on the DJI SRT: duration reported as 728.0 seconds, route preview range of 971 m, and 156 timestamp-sampled tour points.
- Changed C sources compile. Existing unused-variable warnings remain in unrelated legacy code.

## Project decisions to preserve

- Keep FCPXML GPS titles at a one-second cadence. This was chosen to keep telemetry readable and is appropriate for imprecise drone GPS.
- DJI SRT cues in the available fixture are exactly one second apart. Use cue times for elapsed time and do not imply finer location precision than the coordinates provide.
- Keep the GoPro GPMF parser pinned to the recorded upstream commit until a deliberate parser update is reviewed.

## Next roadmap steps

1. Validate highlight timing against an independent GoPro reference and test real 60/80/90 fps clips. Those references are not currently in the repository.
2. Validate distance, speed, heading, altitude, ascent/descent, and stop detection against reference tracks; then refine thresholds based on those comparisons.
3. Validate merged GPX/KML/FCPXML metadata and capture-time policy across more successive clips.
4. Improve KML statistics and previews further if visual review shows issues, including POI tour pacing and route edge cases such as tracks crossing the date line.
5. Add GPX activity-track import and first-generation DJI Mavic Mini telemetry as separate input adapters. Mavic Mini source footage/telemetry is needed to validate its format.
6. Consider motion overlays and a GUI after the shared timing and output behavior are stable.

## Motion overlay prerequisite

The supplied `fcpx-motion-field-notes` skill says to base Motion/FCPXML generator work on a Motion-authored `.motn` template or an FCPXML export containing the desired generator, and to validate the result in Final Cut. Existing FCPXML examples in `examples/fcpxml/` do not contain a Motion generator. Do not invent a `.motn` template from scratch. To continue that feature, provide a Motion-saved template or a small Final Cut project export with the desired generator, then validate the generated probe in Final Cut.

## Resume commands

```sh
git fetch origin
git switch roadmap/elapsed-time-speed
# After PR #1 merges and PR #2 is retargeted:
git switch roadmap/kml-preview
make test
```

The timing regression script uses the sibling `../test` clips by default; those videos are not checked into this repository.
