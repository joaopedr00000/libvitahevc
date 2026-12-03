# Decoder API (experimental)

Include hevc_sw.h. Open with pv_hevc_open(width,height,threads) for slice/low-delay mode, or pv_hevc_open_frame for frame threading. Width/height are maximum accepted dimensions (up to 1280x720); thread count 1–3. Returns NULL on failure. Do not call one instance concurrently. The extracted implementation changes FFmpeg's global log level to quiet; applications sharing FFmpeg should account for this.

Feed one complete Annex B access unit at a time using pv_hevc_decode_picture. Optional header (<=2048 bytes) must contain VPS/SPS/PPS without VCL; only accepted with IDR. Input AU <=2 MiB. reset=true requires an IDR and flushes pending references; use only at explicit recovery or stream start. PTS is copied to the packet; caller chooses time units.

Return 0 means no error, not necessarily a picture. Check produced. Planes and strides are borrowed until the next decoder receive/decode/drain or close; copy them before reuse. Output is even-dimension planar YUV420P, 8-bit. Negative values are errors (including FFmpeg negative codes); do not assume a stable error-code ABI. The inherited single-send/single-receive API is intended for low-delay one-AU streaming fixtures, not general multi-frame packets; AVERROR(EAGAIN) from send is not silently retried.

At end of stream call pv_hevc_drain_picture repeatedly until produced=false; frame threading may delay several outputs. Close via pv_hevc_close. For the legacy RGBA entry point pv_hevc_decode, pitch is pixels, output buffer must hold pitch*height*4 bytes, and IDR flushes the decoder; use the picture API for frame threading and delayed output.

Optional hevc_gxm.h provides a dedicated SDL window/renderer owning display state. Present on the owning UI thread, close before returning to another renderer. It polls SDL events and is not intended for apps already managing the same display. It uploads YUV planes (not zero-copy). Keep the decoder independent and use your own rendering backend if needed.

No API guarantee yet for arbitrary HEVC profiles, HDR, Main10, B-frame streams, CRA recovery, resolution changes beyond configured maximum, network transport, audio sync, or frame pacing.

## Experimental 0.2 API

`pv_hevc_open_frame4(width,height)` requests four frame-decoding workers. It does not change CPU affinity, clocks or kernel settings. The application must explicitly configure and verify all-core access if available. The default open functions retain their original limits. Frame threading increases startup latency and reference memory; drain repeatedly until no output, not a fixed count.

`pv_hevc_gxm_open_ex(textures,no_clear)` accepts two or three textures; `no_clear=true` skips clearing before a full-screen opaque copy. Do not use that mode for partial viewports, blending or overlays needing a cleared background. No VSync or physical scanout guarantee. The default renderer is still two textures with clear enabled. No forced clock changes.
