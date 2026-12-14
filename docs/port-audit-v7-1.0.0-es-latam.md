# V7 Player 1.0.0 port audit — ES-LATAM

Base: `feature/es-latam` at `bbdbd3bd64eb0efd28bc6b2c6c6d3603f904bc4b`.
Reference: public `realityofai32-stack/PS4-IPTV-STREMIO` branch `main`.
Working branch: `feature/v7-1.0-port-review`.

## Ported and built in the review branch

- `stream_quality.*` and `stream_facts.*`: parse advertised stream metadata, rank variants for PS4 suitability, and classify HLS HDR metadata (including case-normalized PQ/HLG values).
- Stremio stream resolution now ranks candidate links using saved audio/subtitle language preferences and PS4 suitability. After playback resolves, the user receives a translated notice for the recommended PS4 option and the best advertised 4K alternative; if none is advertised, the notice says so. This is a recommendation/toast, **not** a full manual multi-source picker.
- `audio_fx.*`: audio filter planning and VOD playback integration for stereo downmix protection and optional dialogue/night processing. Needs console verification on the packaged FFmpeg build.
- `subtitle_style.*`: persisted subtitle styling/presets and migration from legacy size/position/shadow settings. Advanced external subtitle loading and layered bitmap/text subtitle rendering are not ported.
- Safe local diagnostic text export in Settings > Diagnostics. It masks URLs, hostnames, IP addresses and registered credentials; output path is `/data/PS4IPTV/diagnostics-export.txt`. This is not the upstream ZIP export.
- App version set to `0.5.4`; the Windows CMake linker-flag watcher recursion and HLS HDR test-fixture escaping were corrected.

## Build / validation record

- PKG build workflow run: https://github.com/janoprosd-afk/PS4-IPTV/actions/runs/49318451695 — completed successfully on commit `75f573e2fbcdbd28e9ff54b6bdb391ee3f1fa832`.
- Spanish localization host test run: https://github.com/janoprosd-afk/PS4-IPTV/actions/runs/49318480491 — completed successfully on commit `ebc2cfae4991c736af8a158caae7a440daab791d`.
- The generated package is a review build. It has **not** been tested on a physical PS4 Pro; a successful CI build is not proof that all playback filters work on-console.

## Remaining upstream features and safe port order

1. **Manual stream chooser / HLS variant selector.** The quality-ranking core exists, but there is not yet a dedicated list that lets the user select among all source variants or explicitly force the best-4K candidate. Integrate this without logging URLs or changing the existing pPlay/mpv backend.
2. **Advanced subtitles.** The reference's external subtitle and layered text/image modules depend on additional track, filesystem and mpv-patch changes. Do not copy isolated files until the full dependency/build path is mapped.
3. **HDR10/HLG to SDR and GPU scaling.** The reference relies on its matching colour modules, shaders/kernel tables, bridge and GPU dependencies. Do not expose active toggles until those components are ported and validated; default off on unvalidated PS4 Pro paths.
4. **Hardware H.264 decoding.** The reference uses a PS4-specific broker, FFmpeg bridge, backend/session and platform ABI. Port last, retaining a reliable software-decoding fallback and runtime validation.
5. **Live-TV audio options and on-console filter verification.** VOD integration exists, but live playback and the PS4 FFmpeg runtime still need validation.

## Compatibility and preservation constraints

- Keep `feature/es-latam` unchanged; all work remains on `feature/v7-1.0-port-review`.
- Do not replace the pPlay backend wholesale or copy the upstream `CMakeLists.txt`.
- Preserve Spanish UI, GMN Scale, current image/aspect/crop/timer controls and the existing HLS quality selector.
- Upstream notes indicate the base PS4 path is the tested target; PS4 Pro is not confirmed. 4K can reduce frame rate, HDR output is SDR, audio is stereo, AV1 is unsupported, and HTTPS needs TLS 1.2 plus hostname validation.
- Every package intended for console testing must have a unique filename and must be treated as experimental until tested on the target hardware.
