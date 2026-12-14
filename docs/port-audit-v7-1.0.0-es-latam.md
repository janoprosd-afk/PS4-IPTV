# V7 Player 1.0.0 port audit — ES-LATAM

Base: `feature/es-latam` at `bbdbd3bd64eb0efd28bc6b2c6c6d3603f904bc4b`.
Reference: public `realityofai32-stack/PS4-IPTV-STREMIO` branch `main`.
Working branch: `feature/v7-1.0-port-review`.

## Findings from source-tree comparison

The reference contains these subsystems that are not present as matching modules in the ES-LATAM tree:

- Hardware decode: `src/player/hwdec/` (broker, FFmpeg bridge, core, validated backend/session, platform ABI).
- HDR/colour processing: `src/player/colour/` (CPU/GPU implementations, shader/kernel tables and bridge).
- Stream suitability: `src/iptv/stream_quality.*`, `stream_facts.*`, `src/app/stream_choice.*`.
- Audio processing: `src/player/audio_fx.*`.
- Subtitle subsystem: `subtitle_style.*`, `subtitle_text.*`, `subtitle_layers.*`, `subtitle_render.*`, `external_subtitles.*`, preview UI and tests.
- Safe diagnostic export: `src/app/diagnostics_export.*`.

The ES-LATAM branch already has pPlay/mpv playback, track selection, subtitle font support, stability/image presets, stream preflight checks and a PS4 PKG workflow. It does **not** have direct module equivalents for the subsystems listed above. Therefore these cannot be safely enabled by adding menu options alone.

## Port order and acceptance gates

1. **Stream suitability recommendations** — smallest isolated subsystem. Port the scoring/classification model first, then integrate it with the existing quality selector without changing stream URLs or credentials.
2. **Safe diagnostics export** — port redaction/export logic and test that passwords, tokens, hostnames and private addresses are omitted or masked.
3. **Subtitle styling** — integrate only after checking available libass/FreeType versions and current subtitle options; preserve existing track selection.
4. **Audio surround-to-stereo / night processing** — check the exact FFmpeg filters and avoid replacing user-selected audio filters.
5. **HDR10/HLG-to-SDR and GPU scaling** — port only with the matching shader/compiler and GPU dependencies; default off on unvalidated PS4 Pro paths.
6. **Hardware H.264 decoding** — last, because the reference uses a sizeable PS4-specific broker/backend/ABI and validated paths. Require fallback to software decode and runtime validation on console.

## Safety constraints

- Keep `feature/es-latam` unchanged; this is a separate integration branch.
- Do not copy the reference's whole `CMakeLists.txt` or replace the pPlay backend wholesale.
- Do not claim PS4 Pro compatibility until a PKG has built and playback has been tested on the target console.
- Preserve GMN Scale and the existing Spanish image/aspect/timer controls.
- Build artifact must have a new, distinct PKG filename and be validated before sharing.

## Status

This document records the source audit and implementation sequence. It is **not** evidence that any of these features have been ported or that a PKG has been built.
