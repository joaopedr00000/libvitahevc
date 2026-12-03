# Source provenance

- [VitaPlus B11](https://github.com/joaopedr00000/plus-vita/tree/45cd0b61f7854aca1c9a1b4aeb22067eb6c53b3a)
- [Lab 6.1](https://github.com/joaopedr00000/plus-vita/tree/faef6c7aa3e9f5eb996bb8f832e0633d16734fb1)
- Decoder, GXM, Annex B headers, build scripts and tests from B11; test include paths changed for extraction.
- Lab 6.1, affinity and fixture generator from the lab commit; CMake include path, VPK name and title ID adapted to the new repository.
- FFmpeg pinned by original script to f893221c8d89cb798b829bebe71d55e1a3f242fd. Original Vita worker-stack patch included.
- Original AGPL-3.0-only SPDX notices and full LICENSE retained. This project wraps FFmpeg, not an independent reimplementation of HEVC.
- No PSN tokens, game footage, streaming credentials or private diagnostic logs are included.

## 0.2 additions

- [Ultimate Lab 7](https://github.com/joaopedr00000/plus-vita/tree/b841f3807e6eb4ad12bc27c3aa900922e80644e5/laboratory/hevc-ultimate) provided the measured profile and reference.
- [Focus Lab 7.1](https://github.com/joaopedr00000/plus-vita/tree/c90bc0c9a0ce84829fd3e7f5a3e82e2ae8542fc0/laboratory/hevc-720p60-focus) imported with separate VPK title ID VHEVC0002, standalone include path and log filenames. The new decoder and renderer options are adaptations, not a claim that the library already reproduces the benchmark.
