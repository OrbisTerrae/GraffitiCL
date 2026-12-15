# Roadmap implementation status

Updated: 2026-12-15

This handoff records what was implemented, how it was checked, decisions to preserve, and the next work that can be resumed independently of chat history.

## Completed and merged

Both roadmap pull requests are merged into `master`:

1. [PR #1 — Use GPS timing for speed and stops](https://github.com/OrbisTerrae/GraffitiCL/pull/1), merge commit `37ceb5f`
   - Speed is distance divided by actual elapsed sample time, with light smoothing across up to three intervals.
   - SRT cue start/stop times provide media offsets and clip duration; GPS points receive corresponding timestamps.
   - Stop detection uses elapsed stationary time (minimum 8 seconds), and handles a one-point track safely.
   - The existing small movement threshold was preserved because the available drone SRT has one-second cues and quantized, low-resolution coordinates.

2. [PR #2 — Fit KML previews to route timing and bounds](https://github.com/OrbisTerrae/GraffitiCL/pull/2), merge commit `e9fe57e`
   - KML duration uses clip duration rather than sample count.
   - KML route details include average and maximum speed.
   - Initial map view is centered on route bounds with a route-sized range.
   - Route tour samples are chosen by media time, with FlyTo duration based on elapsed time.

The handoff was then updated on `master` in commit `6eee4c0`.

## Validation already run

- `make test` passed on the roadmap changes. The regression suite checks GoPro highlight counts and offsets, duration/frame rate, merged clip timing, and the one-second FCPXML overlay cadence.
- DJI SRT GPX smoke check: 728 timed points in nondecreasing order and 17 stop placemarks detected from repeated low-resolution positions.
- DJI SRT KML smoke check: 728.0-second duration, 971 m preview range, and 156 timestamp-sampled tour points.
- Changed C sources compiled and `git diff --check` passed. Existing unused-variable warnings are in unrelated legacy code.

These checks use the available clips and references. They do not replace validation against independent GoPro highlight references, unusual-frame-rate clips, or additional drone models.

## Decisions to preserve

- Keep FCPXML GPS titles at a one-second cadence. This was chosen to keep telemetry readable and suits the precision of the drone GPS.
- The available DJI SRT cues are exactly one second apart. Use cue timestamps for elapsed time and do not imply better location precision than the coordinates provide.
- Keep the GoPro GPMF parser pinned to its recorded upstream commit until a deliberate parser update is reviewed.
- Use a Motion-authored `.motn` template or an FCPXML export containing the desired generator for Motion overlay work. Do not invent the generator structure from scratch.

## Next steps

### 1. Validate telemetry calculations with independent references

- Obtain GoPro clips with known highlight tags and compare detected marker count and timing to an independent reference.
- Test real 60, 80, and 90 fps footage, including unusual rates such as 80 fps.
- Compare distance, speed, heading, altitude, ascent/descent, and stop detection against reference tracks.
- Record expected values and fixtures so these checks can become repeatable regression coverage.

### 2. Check multi-clip timing and metadata

- Exercise successive clips with different durations, frame rates, and capture times.
- Verify merged GPX, KML, and FCPXML timestamps and metadata stay aligned.
- Define and apply one consistent source for capture date/time across output formats.

### 3. Refine route presentation and event detection

- Visually inspect KML statistics and map previews with representative routes.
- Tune point-of-interest tour pacing and verify edge cases such as routes crossing the date line.
- Improve stop and turn detection only after comparisons against reference tracks; explore motion overlays as a later enhancement.

### 4. Add input sources and interface options

- Add GPX activity-track import as a separate input adapter.
- Investigate first-generation DJI Mavic Mini telemetry as a separate adapter; obtain representative source footage/telemetry before implementation so the format can be tested.
- Consider a graphical interface after command-line processing, timing, and outputs are stable.

## Motion overlay prerequisite

The supplied `fcpx-motion-field-notes` skill requires Motion/FCPXML generator work to start from a Motion-authored template or an FCPXML export containing the desired generator, followed by validation in Final Cut. Existing samples under `examples/fcpxml/` do not contain a Motion generator. To resume that feature, provide a Motion-saved template or a small Final Cut project export with the desired generator and validate the generated probe in Final Cut.

## Resume from the repository

```sh
git fetch origin
git switch master
git pull --ff-only
make test
```

The timing regression script uses sibling `../test` clips by default; those videos are not checked into this repository. If they are unavailable, use the test script's documented fixture setup or acquire the clips before relying on those results.
