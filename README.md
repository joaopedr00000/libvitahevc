# libvitahevc

Experimental HEVC/H.265 software decoding for PlayStation Vita, extracted from [VitaPlus](https://github.com/joaopedr00000/plus-vita). A small C static library wrapping FFmpeg's HEVC decoder, not a new codec or a hardware HEVC decoder.

**Status: experimental 0.2.0 development snapshot.** No hardware validation of this standalone extraction yet.

## Features

- Annex B access units; bounded VPS/SPS/PPS and IDR validation.
- 8-bit planar YUV420 output (borrowed frame planes), optional RGBA conversion.
- Frame or slice threading, 1–3 threads by default; opt-in four-frame-thread API.
- Vita ARMv7 Cortex-A9/NEON FFmpeg build with larger worker stacks.
- Optional SDL2/GXM YUV presentation with two textures by default, optional three textures and no-clear full-screen mode.
- Original Lab 6.1 and 7.1 benchmark sources, including experimental CPU3 affinity and latency instrumentation, kept separate from the production API.

## Build on VitaSDK

```sh
sh tools/build-vita-hevc.sh "$PWD/build/ffmpeg"
cmake -S . -B build/vita -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake" -DFFMPEG_ROOT="$PWD/build/ffmpeg" -DCMAKE_BUILD_TYPE=Release
cmake --build build/vita --parallel
cmake --install build/vita --prefix "$PWD/dist"
```

This produces libvitahevc.a; FFmpeg static archives are separate link dependencies. Add -DVITAHEVC_GXM=ON for the optional renderer (VitaSDL2 required; final application must link its platform dependencies).

## Integrate

Set FFMPEG_ROOT to the target FFmpeg install, then use add_subdirectory(libvitahevc) and target_link_libraries(your_app PRIVATE vitahevc::decoder). For SDL2/GXM use vitahevc::gxm as well. The existing pv_hevc_* API is retained; see [API](docs/API.md).

## Host tests

Install FFmpeg, libavcodec-dev, libavutil-dev, libswscale-dev, pkg-config and CMake. Generate synthetic fixtures using an FFmpeg build containing libx265:

```sh
python3 tools/generate-hevc-test.py build/fixtures
cmake -S . -B build/host -DVITAHEVC_TESTS=ON -DFIXTURE_ROOT="$PWD/build/fixtures"
cmake --build build/host
ctest --test-dir build/host --output-on-failure
```

## 720p60 experimental profile

The VitaPlus Ultimate Lab 7 reached **59.987 FPS** at 1280×720, nominal 2 Mbps, 240/240 decoded and submitted to SDL presentation, in an unpaced short run. A paced, checksum-enabled reference reached **59.079 FPS**. These are software HEVC decode/presentation benchmarks, not measured physical scanout, long-session stability or live streaming. See [720p60 research](docs/720P60.md) for exact conditions.

The new API exposes `pv_hevc_open_frame4(1280,720)` and `pv_hevc_gxm_open_ex(2,true)`. The four-thread call does not unlock CPU3 or pin workers: the host is responsible for verified affinity and clock configuration. Default behavior is unchanged.

## Research

See [provenance](docs/PROVENANCE.md), [benchmark notes](docs/BENCHMARKS.md) [Lab 6.1](laboratory/hevc61/README.md) and [720p60 Focus Lab](laboratory/hevc-720p60-focus/README.md). The lab is a separate harness using FFmpeg directly, not yet a benchmark of the extracted library. CPU3 access requires an externally configured environment; no kernel modifications are shipped.

## License

Extracted VitaPlus modules and scripts retain AGPL-3.0-only. FFmpeg and SDL2 retain their own licenses. When distributing binaries, provide corresponding source, including the exact FFmpeg revision, local patches and build instructions; comply with applicable dependency licenses. Credits to VitaPlus/Pylux contributors, FFmpeg, VitaSDK, SDL2, VitaXMB and community testers.
