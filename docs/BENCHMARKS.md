# Experimental evidence

VitaPlus Lab 6.1 measured decoded and presented frame counts, service latency, arrival lateness, checksums (where enabled), queue depth and CPU affinity.

Example from the author's Lab 6.1 log: 960x540, 60 fps input, 2 Mbps, profile 1, four frame threads, 240 submitted/decoded/shown, rc=0, elapsed_us=2662451, service_p95_us=48432, verify=0, paced=0. This corresponds to about 90 decoded/presented frames per second in an unpaced local run, not measured screen refresh or network streaming performance. This run disabled checksum verification. A separate paced 5 Mbps example (profile 9) completed 240/240, rc=0, elapsed_us=4033469, service_p95_us=64292, arrival_p95_us=80802, arrival_late_frames=11, verify=1. No live PS5 transport was involved.

Lab 6.1 sources are preserved under laboratory/. Generate synthetic stress fixtures with python3 laboratory/hevc5/generate.py build/stress. Build FFmpeg using the original build script, then:

```sh
cmake -S laboratory/hevc61 -B build/lab61 -DCMAKE_BUILD_TYPE=Release -DFFMPEG_ROOT="$PWD/build/ffmpeg" -DFIXTURE_ROOT="$PWD/build/stress"
cmake --build build/lab61
```

Requires VitaSDK, SDL2 and the SDK debug screen sample. The imported lab has a separate title ID VHEVC0001, but still writes original VitaPlus lab journal/log paths; back up existing files before running it. Lab CPU3 experiments require a compatible external environment; the library does not change system affinity or patch the kernel.

Next validation: reproduce paced 540p60 using the library itself; compare frame/slice threading, verify checksums, test repeated open/close, latency distributions and stability on real hardware. Do not infer sustained 60 fps streaming or 720p60 support from unpaced benchmarks.

## December 2, 2026 update

See [720p60 research](720P60.md) for audited Ultimate Lab 7 results. The 720p target is now reached to rounding precision in one short unpaced case, not sustained real-time streaming. The Focus Lab 7.1 is imported for follow-up measurements.
