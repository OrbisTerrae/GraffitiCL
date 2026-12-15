# GraffitiCL

**Turn camera telemetry into a video edit that tells the whole story.**

GraffitiCL reads GPS and timing data embedded in GoPro footage, then builds files you can use in Final Cut Pro or on a map. Bring a route, key moments, and a GPS title overlay into your edit without manually lining up a separate track. It can also turn DJI subtitle telemetry into GPX and KML tracks.

## Make more of your footage

| Create | What you get |
| --- | --- |
| **Final Cut Pro timeline** | FCPXML with clip timing, GoPro highlight markers, and GPS-based titles and points of interest when GPS data is available. A companion `.TAGS.FCPXML` contains the tag markers. |
| **Route file** | GPX track points with location, elevation, and timestamps. Optional temperature and heart-rate fields are synthetic values, not camera measurements. |
| **Map view** | KML route and annotations, including detected stops and available track statistics. |

For GPS titles in FCPXML, the overlay intentionally updates once per second. That cadence keeps noisy or imprecise drone GPS readable in the edit. Clip duration and highlight timing retain fractional-second precision.

## Supported footage

- **GoPro MP4 with embedded GPMF telemetry.** GPS extraction currently handles `GPS5` and `GPRI` records. GoPro highlight tags and video timing are read from the MP4 metadata. The parser is vendored from [GoPro's gpmf-parser](https://github.com/gopro/gpmf-parser); its exact upstream revision is recorded in [`third_party/gpmf-parser/GPMF-parser-UPSTREAM-COMMIT`](third_party/gpmf-parser/GPMF-parser-UPSTREAM-COMMIT).
- **DJI SRT subtitle files.** The parser reads timestamped subtitle telemetry, including GPS and barometer values. Its current format support is aimed at Phantom recordings; first-generation Mavic Mini telemetry is still on the roadmap.
- **A folder of clips.** GraffitiCL scans the folder's immediate entries for uppercase `.MP4` and `.SRT` extensions. With `-M`, successive GoPro clips named like `GOPR2884.MP4`, `GP012884.MP4`, and `GP022884.MP4` can also be combined into a merged output.

Camera metadata varies between models and recording modes. Validate representative footage from your camera before relying on every field or marker.

## Quick start

Build with a C compiler and `make`:

```sh
make
```

Create a Final Cut Pro timeline and map files from one GoPro clip:

```sh
./GraffitiCL -f -g -k GOPR0001.MP4
```

Process a folder, create all standard outputs, and combine successive GoPro clips:

```sh
./GraffitiCL -a /path/to/clips/
```

Run the parsing and reporting path without writing output files:

```sh
./GraffitiCL -n -g GOPR0001.MP4
```

Outputs are written next to the input files. For each input, the usual extensions are `.FCPXML`, `.TAGS.FCPXML`, `.GPX`, and `.KML`, depending on the selected options and available GPS data. Merged successive clips use an `_ML` name.

## How it works

1. **Read the source.** The MP4 reader locates GoPro's timed metadata track; the SRT reader parses DJI subtitle records.
2. **Decode telemetry.** GPMF values are converted into GPS points and clip metadata. GraffitiCL calculates route statistics and detects stops.
3. **Build the timeline.** GoPro highlight metadata and video timing are read alongside GPS data. Successive clips are placed one after another using their measured durations.
4. **Write the selected formats.** The FCPXML, GPX, and KML writers turn the parsed data into files for editing and mapping workflows.

GoPro capture time is taken from embedded `GPSU` metadata when available. The current fallback is the file's creation time on macOS, modification time on other platforms, and then the current time if the file timestamp cannot be read.

## Command options

```text
./GraffitiCL [options] Input_file_or_directory
```

| Option | Description |
| --- | --- |
| `-h` | Show command help. |
| `-v` | Print progress and summary information. |
| `-d` | Print additional debug information. |
| `-n` | Parse and report without writing output files. |
| `-f` | Write FCPXML. |
| `-g` | Write GPX. |
| `-k` | Write KML. |
| `-M` | Combine successive GoPro clips when processing a directory. |
| `-a` | Enable verbose output, FCPXML, GPX, KML, synthetic temperature and heart-rate fields, and successive-clip processing. |
| `-t Celsius` | Set the baseline for the synthetic temperature field. |
| `-r BPM` | Set the baseline for the synthetic heart-rate field. |

`-o` and `-z` are accepted by the legacy command-line parser, but custom output paths and KMZ generation are not documented as supported workflows yet.

## Build and check

```sh
make
make clean
```

The timing regression check requires the sample GoPro clips from the sibling `../test` folder by default. It checks known highlight records, embedded capture time, video duration and frame rate against `ffprobe` when available, the one-second FCPXML overlay cadence, and merged-clip timing. The source clips are not distributed with this repository.

```sh
make test
# Or point the checker at another fixture folder:
python3 tests/timing_regression.py --clips-dir /path/to/clips
```

## Project status

GraffitiCL is an actively evolving command-line tool with working GoPro GPMF and DJI SRT paths. Timing improvements and regression checks are in place, but telemetry support and calculated statistics still need broader validation against clips from different cameras and recording modes. In particular, the checked-in timing fixtures do not cover real 60, 80, or 90 fps footage.

The next improvements are grouped in the [implementation roadmap](docs/implementation-roadmap.md). They include broader marker and high-frame-rate validation, refinements to heading, speed, distance, and stop calculations, more consistent metadata across merged outputs, GPX imports, DJI Mavic Mini support, and a possible graphical interface. Older notes and project history are in [development notes](docs/development-notes.md).

## Project layout

- `src/` — GraffitiCL command-line application and output writers.
- `third_party/` — GoPro GPMF parser and MP4 metadata reader.
- `tests/` — timing regression checker.
- `examples/` — sample XML and frame-rate notes.
- `docs/` — roadmap and development notes.
- `archive/` — retained historical code and documentation.

## License

The project license is in [`LICENSE`](LICENSE). The vendored GoPro parser includes its Apache 2.0 and MIT license files in `third_party/gpmf-parser/`.
